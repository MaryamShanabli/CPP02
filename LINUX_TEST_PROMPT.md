# CPP02 Linux Brutal Verification Prompt

You are an autonomous coding/testing agent working in this repository on **Linux**. Your job is to aggressively verify the mandatory **CPP02** project and produce a complete, evidence-based test report.

The goal is not merely to run the three subject mains. Build strict, exhaustive, randomized, boundary-focused, static-analysis, undefined-behavior, and memory/leak tests. Investigate every discrepancy before deciding whether the bug is in the project or in the test.

Do not claim that a test passed unless you actually ran it. Do not hide unavailable tools, skipped tests, expected crashes, sanitizer findings, or test-expectation mistakes.

---

## 0. Scope and non-negotiable working rules

The project contains only:

```text
ex00/
ex01/
ex02/
GUIDE.md
```

Additional documentation such as this prompt may also exist.

`ex03/` was intentionally removed. **Do not recreate it and do not test BSP/Point.** BSP is optional in the subject.

The mandatory scope is:

- **ex00** — `Fixed` in Orthodox Canonical Form, raw bits, get/set, and lifecycle messages.
- **ex01** — int/float constructors, `toFloat`, `toInt`, and stream insertion.
- **ex02** — comparisons, arithmetic, increment/decrement, and `min`/`max`.

The code must compile as C++98 with:

```bash
c++ -Wall -Wextra -Werror -std=c++98
```

Working rules:

1. Read the project source before writing tests.
2. Do not add bonus features or change the required API.
3. Do not add test files to the repository. Put **all** temporary sources, binaries, logs, and disposable Makefile copies under:

   ```bash
   /tmp/cpp02_tests
   ```

4. Do not modify project mains merely to make output easier to test.
5. Keep required-behavior tests separate from overflow, NaN, infinity, and other out-of-range robustness probes.
6. Never invoke undefined behavior in the main passing suite. Put each deliberate UB probe in its own executable.
7. If a test fails, first check the arithmetic and assumptions in the test. Report any corrected test expectation honestly.
8. If you find a genuine bug in required behavior, explain it, make a minimal fix, rerun the **entire** suite, and report the exact source change.
9. For non-required overflow handling or platform-only robustness issues, report the issue but do not silently change behavior or expand the assignment.
10. Do not run `git add`, `git commit`, or `git push`.
11. At the end, run `make fclean` in every exercise and verify that no build artifacts remain in the repository.
12. `GUIDE.md` and this prompt are explanatory only; the subject and actual C++ behavior are the sources of truth.

At the end, report:

1. Environment and tool availability.
2. What passed, with actual assertion counts where applicable.
3. What failed, with exact commands, expected values, actual values, and classification.
4. What could not be tested and why.
5. Whether you changed project source code.
6. Whether the required ex00–ex02 work is ready to submit.

---

## 1. Environment and repository sanity checks

Record:

```bash
uname -a
getconf LONG_BIT
c++ --version
make --version
command -v g++ clang++ valgrind cppcheck clang-tidy || true
git status --short
```

Explicitly report whether this is the normal 42-style LP64 environment where `int` is 32-bit and `long` is 64-bit. This matters for the large arithmetic tests in section 7.

Verify:

- `ex00`, `ex01`, and `ex02` exist.
- `ex03` does not exist.
- Each exercise contains the mandatory files: `Makefile`, `main.cpp`, `Fixed.hpp`, and `Fixed.cpp`. Inspect any additional files for compliance rather than rejecting them automatically.
- No build artifacts are committed or initially left behind: `.o`, `.obj`, `.a`, `.so`, `.out`, `.exe`, `fixed`, sanitizer binaries, or core dumps.
- Headers have include guards.
- No function implementations are in headers. Static const integral initialization is allowed.
- Headers are self-contained and include their own dependencies.
- All required Orthodox Canonical Form functions exist.
- `_fractionalBits` is private, static, constant, and initialized to `8`.
- `_rawBits` is private.
- No forbidden symbols or libraries are used:
  - `printf`, `malloc`, `calloc`, `realloc`, `free`
  - `using namespace`
  - `friend`
  - STL containers such as `vector`, `list`, `map`, `set`, or `deque`
  - `<algorithm>`
  - C++11-or-later features such as `auto`, `nullptr`, `override`, `constexpr`, `enum class`, `long long`, `decltype`, lambdas, and range-for
- The current implementation is expected to use no dynamic allocation (`new`/`delete`). Dynamic allocation is not inherently forbidden by the subject, so if it appears, inspect ownership and cleanup instead of automatically calling it a violation.
- `roundf` is the only special math function needed and is authorized.
- Every required output message ends with a newline.

Suggested source-only checks:

```bash
find . -maxdepth 2 -type f | sort
grep -RInE '\b(printf|malloc|calloc|realloc|free|friend|auto|nullptr|override|constexpr|decltype|new|delete)\b|using namespace|std::(vector|list|map|set|deque)|#include[[:space:]]*<algorithm>|enum class|long long' ex00 ex01 ex02 || true
```

Inspect any regex match manually instead of blindly treating it as a violation.

### Header independence and double inclusion

For every exercise, create a temporary translation unit whose first project include is `Fixed.hpp`, include it twice, and compile it with the matching `Fixed.cpp`:

```cpp
#include "Fixed.hpp"
#include "Fixed.hpp"

int main(void)
{
    Fixed value;
    return (value.getRawBits());
}
```

Compile once per exercise using strict flags and `-pedantic-errors`. The program must compile, link, run, print the expected default/getter messages, and return `0`.

Also verify that `ex01` and `ex02` headers compile without relying on a prior `<iostream>` include; their own `<ostream>` dependency must be sufficient.

---

## 2. Build and Makefile tests

For each exercise, run from inside its directory:

```bash
make re
make
make clean
make fclean
make re
```

Verify:

- `make re` builds successfully with no warnings.
- The second `make` does not recompile or relink unnecessarily.
- `make clean` removes object files but leaves the executable.
- `make fclean` removes object files and the executable.
- The final `make re` rebuilds from scratch.
- The executable is named `fixed`.
- The Makefile uses `c++` and includes `-Wall -Wextra -Werror -std=c++98`.
- No source file is omitted from `SRCS`.
- Header dependencies are present and correct.

### Dependency tests on disposable copies

Copy each exercise to `/tmp/cpp02_tests/makecheck/exNN` and perform these checks there, not on the originals:

1. Build with `make re`.
2. Run `make` again and prove no compiler/linker command runs.
3. `touch Fixed.hpp`, run `make`, and prove both `main.o` and `Fixed.o` rebuild and the executable relinks.
4. Rebuild, `touch Fixed.cpp`, run `make`, and prove only `Fixed.o` recompiles before relinking.
5. Rebuild, `touch main.cpp`, run `make`, and prove only `main.o` recompiles before relinking.
6. Recheck `clean` and `fclean` by inspecting the filesystem, not just command output.

If timestamps are too coarse for reliable `touch` tests, use a short delay or controlled timestamps on the disposable copy.

Finally run `make fclean` in the real exercise directories.

---

## 3. Test-harness design requirements

Create separate temporary harnesses for ex00, ex01, ex02, division by zero, large arithmetic, and deliberate UB probes.

Compile project code and harnesses as C++98. Do not use C++11 conveniences in the tests themselves.

Each harness should:

- Count checks and failures.
- Print a final `passed/total` summary.
- Return `0` only when every check passes.
- Give each assertion a useful name.
- Cap repeated failure printing so one systematic bug does not generate millions of lines.
- Test values through the public API, especially `setRawBits` and `getRawBits`.
- Verify that operations preserve their operands where required.

`getRawBits()` prints a message. During exhaustive loops, redirect `std::cout` to a **discarding `std::streambuf`** and restore it before the summary. Do not capture millions of lifecycle lines in a growing `std::ostringstream`, and do not let them flood the terminal.

Use exact integer/raw assertions wherever possible. Use exact float equality only for values exactly representable under the power-of-two scale. Do not replace raw tests with approximate `toFloat()` comparisons.

Run the normal harnesses at both `-O0` and `-O2` when practical. A result that changes with optimization must be investigated for undefined behavior or a bad test.

---

## 4. Subject main output tests

Build and run each original subject `main.cpp`. Capture stdout and exit status.

### ex00 expected complete output

```text
Default constructor called
Copy constructor called
Default constructor called
Copy assignment operator called
getRawBits member function called
0
getRawBits member function called
0
getRawBits member function called
0
Destructor called
Destructor called
Destructor called
```

### ex01 expected complete output

```text
Default constructor called
Int constructor called
Float constructor called
Copy constructor called
Float constructor called
Copy assignment operator called
Destructor called
a is 1234.43
b is 10
c is 42.4219
d is 10
a is 1234 as integer
b is 10 as integer
c is 42 as integer
d is 10 as integer
Destructor called
Destructor called
Destructor called
Destructor called
```

### ex02 expected numeric output sequence

Lifecycle messages may be interleaved in a compiler-dependent way. Removing those messages must leave exactly:

```text
0
0.00390625
0.00390625
0.00390625
0.0078125
10.1016
10.1016
```

Every subject main must exit with status `0`.

---

## 5. ex00 brutal tests

Create `/tmp/cpp02_tests/ex00_test.cpp`, include `ex00/Fixed.hpp`, and link against `ex00/Fixed.cpp`.

### Raw storage and Orthodox Canonical Form

Test:

- Default construction produces raw `0`.
- `getRawBits()` works on a const object.
- `setRawBits()`/`getRawBits()` round-trip all of:
  - `0`, `1`, `-1`
  - `1234`, `-1234`
  - `INT_MAX`, `INT_MIN`
- Copy construction from const and non-const objects preserves the raw value.
- Changing the original after copying does not change the copy.
- Copy assignment from const and non-const objects preserves the raw value.
- Changing the source after assignment does not change the destination.
- Self-assignment preserves the value.
- `&(a = a) == &a`, proving assignment returns `*this` by reference.
- Chained assignment `c = b = a` copies the correct value and leaves the source unchanged.

### Lifecycle messages

For this exact block:

```cpp
{
    Fixed a;
    Fixed b(a);
    Fixed c;
    c = b;
    (void)c.getRawBits();
}
```

Expected counts:

- `Default constructor called`: 2
- `Copy constructor called`: 1
- `Copy assignment operator called`: 1
- `getRawBits member function called`: 1
- `Destructor called`: 3

Also ensure no ex01 constructor messages appear in ex00.

### Allocation-aware lifecycle test

In a separate leak harness, exercise:

- `new Fixed`
- `new Fixed(existing)`
- assignment and self-assignment
- `delete` in the correct order
- a dynamically allocated array of `Fixed`, element writes/copies, and `delete[]`

Run this under Valgrind and ASan later. The project itself should not allocate internally.

---

## 6. ex01 brutal tests

Create `/tmp/cpp02_tests/ex01_test.cpp`. Run it against **both** `ex01/Fixed.cpp` and `ex02/Fixed.cpp` so ex02 cannot regress ex01 behavior.

### Int constructor and `toInt`

Verify raw values and integer round trips:

| Value | Expected raw |
|---:|---:|
| `0` | `0` |
| `1` | `256` |
| `-1` | `-256` |
| `42` | `10752` |
| `-42` | `-10752` |
| `127` | `32512` |
| `-128` | `-32768` |
| `8388607` | `2147483392` |
| `-8388608` | `INT_MIN` |

The last two are the largest positive and smallest negative integer inputs whose scaled raw representation fits a 32-bit `int`.

### Float constructor and `toFloat`

Verify raw values:

| Value | Expected raw |
|---:|---:|
| `0.0f` | `0` |
| `-0.0f` | `0` |
| `1.0f` | `256` |
| `-1.0f` | `-256` |
| `1.5f` | `384` |
| `-1.5f` | `-384` |
| `0.5f` | `128` |
| `-0.5f` | `-128` |
| `1.0f / 256.0f` | `1` |
| `-1.0f / 256.0f` | `-1` |
| `42.42f` | `10860` |
| `-42.42f` | `-10860` |
| `1234.4321f` | `316015` |
| `0.001953125f` | `1` |
| `-0.001953125f` | `-1` |
| `0.999f` | `256` |
| `-0.999f` | `-256` |
| `0.001f` | `0` |
| `0.002f` | `1` |
| `-0.001f` | `0` |
| `-0.002f` | `-1` |
| `8388607.0f` | `2147483392` |
| `-8388608.0f` | `INT_MIN` |

Verify exact `toFloat()` values where applicable:

- `0.0f` → `0.0f`
- `1.0f` → `1.0f`
- `-1.0f` → `-1.0f`
- `1.5f` → `1.5f`
- `-1.5f` → `-1.5f`
- `0.5f` → `0.5f`
- `-0.5f` → `-0.5f`
- `1.0f / 256.0f` → `0.00390625f`
- `-1.0f / 256.0f` → `-0.00390625f`
- `42.42f` → `42.421875f`
- `1234.4321f` → `1234.43359375f`

### Halfway rounding sweep

For every integer `n` from `-1000` through `1000`, construct:

```cpp
float value = (static_cast<float>(n) + 0.5f) / 256.0f;
Fixed f(value);
```

These values are exact halfway cases. Expected raw is:

```cpp
n >= 0 ? n + 1 : n
```

This verifies `roundf`-style halfway rounding away from zero on both sides.

### Exhaustive raw conversion sweeps

Using one reusable `Fixed` object:

1. For every raw value from `-262144` through `262144`:
   - `toFloat()` must equal `static_cast<float>(raw) / 256.0f`.
   - `toInt()` must equal `raw / 256` on the target GCC/Linux platform.
2. For every raw value from `-65536` through `65536`:
   - Convert `static_cast<float>(raw) / 256.0f` through the float constructor.
   - The resulting raw value must equal the original raw value.
3. Separately set raw to `INT_MIN` and `INT_MAX` and verify `toInt()` and `toFloat()` against the same well-defined conversion formulas.

### `toInt()` truncation

On the target compiler, integer division truncates toward zero. Verify:

| Value | Expected `toInt()` |
|---:|---:|
| `1.5f` | `1` |
| `-1.5f` | `-1` |
| `0.5f` | `0` |
| `-0.5f` | `0` |
| `42.99f` | `42` |
| `-42.99f` | `-42` |

The subject does not separately define negative rounding; record actual behavior and do not invent a failure if it matches normal C++ integer conversion.

### Copy and const behavior

Test:

- Copy construction from const and non-const objects.
- Copy assignment from const and non-const objects.
- Self-assignment and chained assignment.
- `toFloat()`, `toInt()`, `getRawBits()`, and `operator<<` on const objects.
- Object independence after every copy/assignment.

### Stream insertion

Verify exact default-format strings:

| Value | Expected output |
|---:|---|
| `Fixed(0)` | `0` |
| `Fixed(10)` | `10` |
| `Fixed(1.5f)` | `1.5` |
| `Fixed(-1.5f)` | `-1.5` |
| `Fixed(1.0f / 256.0f)` | `0.00390625` |
| `Fixed(-1.0f / 256.0f)` | `-0.00390625` |
| `Fixed(42.42f)` | `42.4219` |
| `Fixed(1234.4321f)` | `1234.43` |

Also verify:

- The returned `std::ostream &` is the original stream.
- Chaining works: `out << Fixed(1) << ' ' << Fixed(2)` gives `1 2`.
- Standard formatting is preserved:
  - `std::fixed << std::setprecision(3)` with `Fixed(1)` gives `1.000`.
  - `std::scientific << std::setprecision(2)` with `Fixed(1.5f)` gives the target library's correct scientific representation, normally `1.50e+00` on Linux.

### Message counts

For this block:

```cpp
{
    Fixed a;
    Fixed b(10);
    Fixed c(42.42f);
    Fixed d(b);
    a = Fixed(1234.4321f);
    (void)d;
}
```

Expected counts:

- `Default constructor called`: 1
- `Int constructor called`: 1
- `Float constructor called`: 2
- `Copy constructor called`: 1
- `Copy assignment operator called`: 1
- `Destructor called`: 5

---

## 7. ex02 brutal tests

Create `/tmp/cpp02_tests/ex02_test.cpp` and link against `ex02/Fixed.cpp`.

Use a helper that reads raw values through the public getter. Keep constructor/getter output discarded during large loops.

### Comparison operators

Test all six operators with less, equal, greater, positive, negative, and raw-extreme values:

- `>`, `<`, `>=`, `<=`, `==`, `!=`
- Equal cases for every operator.
- `Fixed(-1) < Fixed(1)`.
- Raw `INT_MIN` compared with raw `INT_MAX`, without performing overflowing arithmetic.

Then exhaustively test **every pair** `(ra, rb)` where both values run from `-256` through `256`:

```text
(a > b)  == (ra > rb)
(a < b)  == (ra < rb)
(a >= b) == (ra >= rb)
(a <= b) == (ra <= rb)
(a == b) == (ra == rb)
(a != b) == (ra != rb)
```

This is 263,169 ordered pairs and 1,579,014 comparison assertions.

### Addition and subtraction table

| Expression | Expected raw |
|---|---:|
| `Fixed(1) + Fixed(2)` | `768` |
| `Fixed(1) - Fixed(2)` | `-256` |
| `Fixed(1.5f) + Fixed(2.25f)` | `960` |
| `Fixed(1.5f) - Fixed(2.25f)` | `-192` |
| `Fixed(-1.5f) + Fixed(2.0f)` | `128` |
| `Fixed(-1.5f) - Fixed(2.0f)` | `-896` |
| `Fixed(42.42f) + Fixed(10.0f)` | `13420` |
| `Fixed(42.42f) - Fixed(10.0f)` | `8300` |
| `Fixed(42) + Fixed(0)` | `10752` |
| `Fixed(42) - Fixed(0)` | `10752` |

### Multiplication table

| Expression | Expected raw |
|---|---:|
| `Fixed(1.5f) * Fixed(2.0f)` | `768` |
| `Fixed(-1.5f) * Fixed(2.0f)` | `-768` |
| `Fixed(0.5f) * Fixed(0.5f)` | `64` |
| `Fixed(2.5f) * Fixed(4.0f)` | `2560` |
| `Fixed(42.42f) * Fixed(2.0f)` | `21720` |
| `Fixed(42) * Fixed(0)` | `0` |
| `Fixed(42) * Fixed(1)` | `10752` |

Also verify the subject expression:

```cpp
Fixed const b(Fixed(5.05f) * Fixed(2));
```

Expected raw is `2586`, and default stream output is `10.1016`.

### Division table

| Expression | Expected raw |
|---|---:|
| `Fixed(3.0f) / Fixed(1.5f)` | `512` |
| `Fixed(-3.0f) / Fixed(1.5f)` | `-512` |
| `Fixed(1.0f) / Fixed(2.0f)` | `128` |
| `Fixed(2.0f) / Fixed(3.0f)` | `170` |
| `Fixed(1.0f) / Fixed(0.5f)` | `512` |
| `Fixed(0.5f) / Fixed(1.0f)` | `128` |
| `Fixed(42.42f) / Fixed(2.0f)` | `5430` |
| `Fixed(0) / Fixed(1)` | `0` |
| `Fixed(42) / Fixed(1)` | `10752` |

The `2 / 3` raw result is `170` because integer arithmetic truncates toward zero. Verify actual behavior and report any difference.

### Exhaustive safe arithmetic sweep

For every ordered raw pair `(ra, rb)` from `-256` through `256`, verify:

```text
raw(a + b) = ra + rb
raw(a - b) = ra - rb
raw(a * b) = (ra * rb) / 256
raw(a / b) = (ra * 256) / rb, only when rb != 0
```

All intermediates in this particular range fit `int`.

After every operation, verify that both operands still have their original raw values.

### Deterministic randomized arithmetic sweep

Run at least 50,000 ordered pairs. Use a reproducible C++98-compatible generator, for example:

```cpp
state = (state * 1103515245UL + 12345UL) & 0xffffffffUL;
ra = static_cast<int>(state % 8193UL) - 4096;
// Advance state again using the same formula for rb.
```

Start with `state = 123456789UL`.

For every pair, check addition, subtraction, multiplication, comparisons, and division when `rb != 0`, using integer reference arithmetic. These ranges keep the expected results and intermediates within `int`.

Use additional independent seeds if practical. Random tests supplement rather than replace the exhaustive sweep.

### Const arithmetic and result semantics

Verify these compile and produce correct raw values:

| Expression | Expected raw |
|---|---:|
| const `1.5f` + const `2.0f` | `896` |
| const `1.5f` - const `2.0f` | `-128` |
| const `1.5f` * const `2.0f` | `768` |
| const `1.5f` / const `2.0f` | `192` |

Also verify:

- Arithmetic results are new values, not aliases to either operand.
- Both operands remain unchanged.
- Chained arithmetic respects normal operator precedence and associativity.
- Raw `INT_MAX - 256` plus `Fixed(1)` gives raw `INT_MAX`.
- Raw `INT_MIN + 256` minus `Fixed(1)` gives raw `INT_MIN`.

### Large but representable LP64 arithmetic

Run this as a separate `/tmp/cpp02_tests/ex02_large_test.cpp` so a platform limitation cannot be confused with ordinary arithmetic failure.

On the expected 64-bit-Linux/LP64 environment, verify:

| Expression | Expected raw |
|---|---:|
| `Fixed(1000) * Fixed(1000)` | `256000000` |
| `Fixed(-1000) * Fixed(1000)` | `-256000000` |
| `Fixed(1000000) / Fixed(1)` | `256000000` |
| `Fixed(-1000000) / Fixed(1)` | `-256000000` |
| `Fixed(2896) * Fixed(2896)` | `2147024896` |
| `Fixed(8388607) * Fixed(1)` | `2147483392` |
| `Fixed(-8388608) * Fixed(1)` | `INT_MIN` |
| `Fixed(8388607) / Fixed(1)` | `2147483392` |
| `Fixed(-8388608) / Fixed(1)` | `INT_MIN` |

These cases are important because the final raw result fits `int`, but intermediates may exceed 32-bit `long`.

- On LP64 Linux, `long` is 64-bit and these intermediates fit.
- On a platform where `long` is 32-bit, the same source can overflow even though the final result is representable.
- Record `getconf LONG_BIT` and classify a 32-bit-`long` failure as a portability issue, not as proof of a 42 Linux failure.

Do not “fix” a bad expected value. For example, `1000 * 1000` represents `1000000`, whose raw value is exactly `256000000`.

### Increment and decrement

Verify:

- Prefix increment returns the updated object by reference: `&++a == &a` expressed with a named reference.
- Postfix increment returns the old value and updates the original.
- Prefix decrement returns the updated object by reference.
- Postfix decrement returns the old value and updates the original.
- The postfix result is an independent copy; modifying it does not modify the original.
- Increment from raw `0` gives raw `1`.
- Decrement from raw `0` gives raw `-1`.
- Increment from `Fixed(-1)` gives raw `-255`.
- Decrement from `Fixed(-1)` gives raw `-257`, because `Fixed(-1)` starts at raw `-256`.
- Crossing zero works in both directions.
- Epsilon is exactly `1 / 256 = 0.00390625`.
- `Fixed one(1); ++one;` gives raw `257` and `one > Fixed(1)`.
- `one - Fixed(1)` converts to exactly `1.0f / 256.0f`.

For every raw value from `-10000` through `10000`, test all four operators, their return values, and object state.

Safe boundary tests, which must not overflow:

- Pre-increment raw `INT_MAX - 1` to `INT_MAX`.
- Post-increment raw `INT_MAX - 1` to `INT_MAX`, checking old and new values.
- Pre-decrement raw `INT_MIN + 1` to `INT_MIN`.
- Post-decrement raw `INT_MIN + 1` to `INT_MIN`, checking old and new values.

Incrementing raw `INT_MAX` or decrementing raw `INT_MIN` belongs only in the isolated UB section.

### `min` and `max`

Verify all four overloads and their exact signatures:

- Non-const `min(Fixed &, Fixed &)` returns a reference to the smaller object.
- Non-const `max(Fixed &, Fixed &)` returns a reference to the larger object.
- Const overloads return const references to existing arguments.
- Mixed constness selects the const overload.
- Modifying a non-const returned reference modifies the selected original object.
- The unselected object remains unchanged.
- Equal values return a valid reference to one of the arguments; do not require a particular tie-breaker.
- Negative values work.
- Calling `min`/`max` with the same object twice is valid.

Use function pointers to force overload resolution and verify signatures:

```cpp
Fixed &(*mutableMin)(Fixed &, Fixed &) = &Fixed::min;
Fixed &(*mutableMax)(Fixed &, Fixed &) = &Fixed::max;
Fixed const &(*constMin)(Fixed const &, Fixed const &) = &Fixed::min;
Fixed const &(*constMax)(Fixed const &, Fixed const &) = &Fixed::max;
```

Be careful with stateful tests: after modifying `a` through `min(a, b)`, recompute which argument `max(a, b)` should select instead of assuming it is still `b`.

### Assignment and stream insertion of results

Verify:

- Chained and self-assignment.
- `1.5f + 2.25f` streams as `3.75`.
- `1.5f - 2.25f` streams as `-0.75`.
- `1.5f * 2.0f` streams as `3`.
- `3.0f / 1.5f` streams as `2`.

### Division by zero

The subject explicitly says a crash is acceptable. Put this in its own executable:

```cpp
Fixed a(1);
Fixed b(0);
Fixed c = a / b;
(void)c;
```

Run it carefully so it does not stop the test script or leave a core dump:

```bash
ulimit -c 0
set +e
./divzero > /tmp/cpp02_tests/divzero.out 2>&1
status=$?
set -e
if [ "$status" -eq 0 ]; then
    echo "FAIL: division by zero returned normally"
else
    echo "PASS: division by zero terminated with status $status (allowed)"
fi
```

Do not classify the permitted crash as a project failure. Do not run the main passing suite with a zero divisor.

---

## 8. Isolated undefined-behavior and out-of-range probes

These are robustness observations, **not automatically subject failures**. The class has a finite raw `int` representation, and the subject does not require saturation, exceptions, arbitrary precision, NaN, or infinity support.

Compile every probe separately with UBSan and `-fno-sanitize-recover=all`, then run them one at a time. Never combine them into the safe suite.

Probe at least:

1. `Fixed(8388608)` — scaled integer result exceeds `INT_MAX`.
2. `Fixed(-8388609)` — scaled integer result is below `INT_MIN`.
3. Float constructor with a huge finite value such as `1.0e20f`.
4. Float constructor with positive infinity.
5. Float constructor with quiet NaN.
6. Addition where raw `INT_MAX + 1` would overflow.
7. Subtraction where raw `INT_MIN - 1` would overflow.
8. Multiplication whose final raw result is outside `int`.
9. Division whose final raw result is outside `int`.
10. Prefix and postfix increment at raw `INT_MAX`.
11. Prefix and postfix decrement at raw `INT_MIN`.
12. Division by zero, keeping in mind that the subject permits a crash.

For each probe, record:

- Source snippet.
- Compiler and sanitizer flags.
- Exit status.
- Sanitizer diagnostic, if any.
- Whether the input/result is outside the representable fixed-point range.

Do not require a specific crash, wrapped value, or saturation result for UB. Do not mark the safe suite failed because an isolated, out-of-range probe has undefined behavior. Do not add overflow handling merely to make these probes look clean unless the user explicitly requests that feature.

The large tests in section 7 are different: their **final raw results are representable**, so they are valid LP64 arithmetic tests and must pass on the target platform.

---

## 9. Memory, leak, and undefined-behavior testing

Use normal non-sanitizer binaries for Valgrind. Use separately compiled sanitizer binaries for ASan/UBSan. Do not run an ASan binary under Valgrind.

### Valgrind

Run on:

- Each original subject main.
- ex00 functional harness.
- ex01 harness built against ex01.
- The same ex01 harness built against ex02.
- ex02 exhaustive operator harness.
- Large-but-representable arithmetic harness.
- Dynamic allocation lifecycle/array harness.

Use:

```bash
valgrind \
  --leak-check=full \
  --show-leak-kinds=all \
  --errors-for-leak-kinds=all \
  --track-origins=yes \
  --error-exitcode=1 \
  ./program
```

Save each full log under `/tmp/cpp02_tests/logs`. Report:

- Definitely/indirectly/possibly lost bytes.
- Still-reachable bytes separately.
- Invalid reads/writes.
- Uninitialized-value findings.
- Actual exit status.

Do not run the expected division-by-zero crash as a required clean Valgrind test.

### ASan and UBSan safe builds

Compile each safe harness with:

```bash
c++ -Wall -Wextra -Werror -std=c++98 -pedantic-errors \
  -O1 -g -fno-omit-frame-pointer \
  -fsanitize=address,undefined -fno-sanitize-recover=all \
  harness.cpp Fixed.cpp -o harness_san
```

Run with:

```bash
ASAN_OPTIONS=detect_leaks=1:halt_on_error=1 \
UBSAN_OPTIONS=halt_on_error=1:print_stacktrace=1 \
./harness_san
```

Every safe test must finish with its normal passing summary and no sanitizer diagnostic.

If combined ASan/UBSan is unavailable, try them separately and report the limitation. If LeakSanitizer is unavailable, rely on Valgrind and say so.

### Runtime library checks

Compile all translation units consistently with:

```bash
-D_GLIBCXX_DEBUG
```

Rerun the functional suites. Do not mix debug and non-debug standard-library objects in one binary.

### Optimization matrix

When practical, run the normal ex01 and ex02 suites at both `-O0` and `-O2`. Investigate any difference instead of assuming the compiler is wrong.

---

## 10. Static analysis and strictness

Required:

- Compile every exercise with `-Wall -Wextra -Werror -std=c++98`.
- Compile headers and harnesses with `-pedantic-errors`.
- Confirm include guards and self-contained headers by compilation.
- Confirm no header function implementations.
- Confirm no forbidden functions/features.
- Audit any project `new`/`delete` for correct ownership and cleanup; the current implementation is expected to contain neither.

If available, also run:

```bash
clang++ -Wall -Wextra -Werror -std=c++98 -pedantic-errors \
  main.cpp Fixed.cpp -o /tmp/cpp02_tests/clang_fixed
```

Run the resulting program and compare behavior with GCC.

GCC analyzer:

```bash
c++ -Wall -Wextra -Werror -std=c++98 -fanalyzer \
  -c Fixed.cpp -o /tmp/cpp02_tests/Fixed-analyzer.o
```

Cppcheck, if installed:

```bash
cppcheck --enable=all --std=c++98 --error-exitcode=1 \
  --suppress=missingIncludeSystem ex00 ex01 ex02
```

Run `clang-tidy` only if it can parse the C++98 sources correctly. Report tool/version limitations rather than silently skipping them.

A static analyzer warning is a finding to investigate, not automatic proof of a bug. Conversely, a clean analyzer does not replace runtime tests.

---

## 11. Final cleanup and evidence checks

Before the final report:

1. Rerun every required test after any source change.
2. Run `make fclean` in all three real exercise directories.
3. Remove any accidental core dumps or binaries from the repository.
4. Verify:

   ```bash
   find ex00 ex01 ex02 -maxdepth 1 -type f | sort
   git status --short
   git diff --check
   ```

5. Confirm that only intentional project fixes, if any, are modified.
6. Keep all test harnesses and logs in `/tmp/cpp02_tests`, not in the repository.
7. Do not commit or push anything.

---

## 12. Required final report format

```text
# CPP02 Linux Brutal Test Report

## Environment
- OS/kernel:
- Architecture and LONG_BIT:
- Compiler(s) and version(s):
- Make version:
- Valgrind available/version:
- ASan available: yes/no
- UBSan available: yes/no
- LeakSanitizer available: yes/no
- Other analyzers:

## Repository/compliance checks
- Mandatory files:
- Include guards/self-contained headers:
- Orthodox Canonical Form:
- Forbidden constructs:
- Makefile/dependency tests:
- Repository cleanup:

## Passed
- Strict builds:
- Subject mains:
- ex00 functional tests: actual counts
- ex01 functional tests: actual counts
- ex01 behavior inherited by ex02: actual counts
- ex02 comparison tests: actual counts
- ex02 arithmetic tests: actual counts
- ex02 increment/decrement tests: actual counts
- ex02 min/max tests: actual counts
- Large representable LP64 arithmetic:
- Division-by-zero allowed termination:
- Valgrind:
- ASan/UBSan safe suites:
- Static analysis:

## Failed
For every failure:
- Test name:
- Exact command:
- Expected:
- Actual:
- Full relevant output:
- Classification: required code bug / test-expectation bug / platform limitation /
  out-of-range robustness observation / unavailable tool

## Isolated UB observations
- List each probe and result separately.
- Do not mislabel permitted or out-of-range behavior as a required failure.

## Could not test
- Tool/environment limitation:
- Why:
- What was used instead:

## Source changes
- None, or list every changed file and why.
- Include the final full-suite result after any change.

## Final verdict
- Required ex00-ex02 behavior ready to submit: yes/no
- Remaining caveats:
- Git status and artifacts left behind:
```

Do not write “all tests passed” if any required test failed, was skipped, or could not be run. Distinguish a clean required suite from optional robustness findings. Include actual numbers and evidence, not just general statements.
