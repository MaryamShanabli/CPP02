# CPP02 Linux Verification Prompt

You are an autonomous coding/testing agent working in this repository. Your job is to fully verify the mandatory **CPP02** project on Linux and produce a complete test report.

The project contains only:

```text
ex00/
ex01/
ex02/
GUIDE.md
```

`ex03/` was intentionally removed. Do not recreate it and do not test BSP/Point.

The mandatory scope is:

- **ex00** — `Fixed` in Orthodox Canonical Form, raw bits, get/set, lifecycle messages.
- **ex01** — int/float constructors, `toFloat`, `toInt`, stream insertion.
- **ex02** — comparisons, arithmetic, increment/decrement, `min`/`max`.

The code is supposed to be C++98 and must compile with:

```bash
c++ -Wall -Wextra -Werror -std=c++98
```

Do not add bonus features. Do not add test files to the repository. Put all temporary test harnesses under:

```bash
/tmp/cpp02_tests
```

At the end, report:

1. What passed.
2. What failed, with exact command and output.
3. What you could not test, and why.
4. Whether you changed any project source code.

If you find a genuine bug, explain it clearly, fix it, rerun the full suite, and report the change. Do not silently change behavior just to make a test pass.

---

## 1. Repository sanity checks

From the repository root, verify:

- `ex00`, `ex01`, and `ex02` exist.
- `ex03` does not exist.
- Each exercise contains `Makefile`, `main.cpp`, `Fixed.hpp`, and `Fixed.cpp`.
- No build artifacts are committed or left behind: `.o`, `.a`, `.so`, `.out`, `.exe`, `fixed`.
- `GUIDE.md` may exist; it is explanatory only, not a source of truth.
- Headers have include guards.
- No function implementations are in headers, except the allowed static const initialization.
- Headers are self-contained.
- No forbidden symbols or libraries are used:
  - `printf`, `malloc`, `calloc`, `realloc`, `free`
  - `using namespace`
  - `friend`
  - STL containers such as `vector`, `list`, `map`
  - `<algorithm>`
  - C++11 or later features: `auto`, `nullptr`, `override`, `constexpr`, `enum class`, `long long`, range-for, etc.
- No dynamic allocation in project code: no `new` or `delete`.

Suggested checks:

```bash
find . -maxdepth 2 -type f | sort
grep -RInE 'printf|malloc|calloc|realloc|free|using namespace|friend|std::vector|std::list|std::map|#include <algorithm>|nullptr|constexpr|enum class|long long' ex00 ex01 ex02
```

Compile a temporary translation unit that includes each header twice to verify include guards:

```cpp
#include "Fixed.hpp"
#include "Fixed.hpp"
int main(void) { return (0); }
```

Compile it once for each exercise with the correct include path.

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
- The second `make` does not relink unnecessarily.
- `make clean` removes object files.
- `make fclean` removes object files and the executable.
- `make re` rebuilds from scratch.
- The executable is named `fixed` for ex00, ex01, and ex02.
- The Makefile uses `c++` and includes `-Wall -Wextra -Werror -std=c++98`.
- No source file is silently omitted from `SRCS`.

If the Makefile does not build with the exact required flags, report it as a failure.

---

## 3. Subject main output tests

Run each subject `main.cpp` and compare the output.

### ex00 expected output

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

### ex01 expected output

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

### ex02 expected numeric output lines

Constructor/destructor messages may appear in a compiler-dependent order. The numeric value lines must be:

```text
0
0.00390625
0.00390625
0.00390625
0.0078125
10.1016
10.1016
```

Also verify that the program exits with status `0`.

---

## 4. ex00 edge-case tests

Create a temporary test harness that includes `Fixed.hpp` and links against `ex00/Fixed.cpp`.

Test:

- Default constructor produces raw bits `0`.
- `setRawBits(1234)` then `getRawBits()` returns `1234`.
- `setRawBits(-1234)` then `getRawBits()` returns `-1234`.
- `setRawBits(0)` then `getRawBits()` returns `0`.
- Copy constructor copies the raw value.
- Changing the original after copying does not change the copy.
- Copy assignment copies the raw value.
- Changing the original after assignment does not change the assigned object.
- Self-assignment preserves the value: `a = a;`.
- Chained assignment works: `c = b = a;`.
- `getRawBits()` can be called on a `const Fixed` object.
- Message counts for this block:

```cpp
{
    Fixed a;
    Fixed b(a);
    Fixed c;
    c = b;
    (void)c.getRawBits();
}
```

Expected message counts:

- `Default constructor called`: 2
- `Copy constructor called`: 1
- `Copy assignment operator called`: 1
- `getRawBits member function called`: 1
- `Destructor called`: 3

Run the test harness under leak checking later.

---

## 5. ex01 edge-case tests

Create a temporary test harness that includes `Fixed.hpp` and links against `ex01/Fixed.cpp`.

### Int constructor and `toInt`

Verify raw values:

| Value | Expected raw |
|---:|---:|
| `0` | `0` |
| `1` | `256` |
| `-1` | `-256` |
| `42` | `10752` |
| `-42` | `-10752` |
| `127` | `32512` |
| `-128` | `-32768` |

Verify `toInt()` returns the original integer for those values.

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
| `1234.4321f` | `316015` |
| `0.001953125f` | `1` |
| `-0.001953125f` | `-1` |
| `0.999f` | `256` |
| `0.001f` | `0` |
| `0.002f` | `1` |
| `-0.001f` | `0` |
| `-0.002f` | `-1` |

Verify `toFloat()` values:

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

### `toInt` truncation

The current implementation uses integer division, so negative values truncate toward zero. Verify:

| Value | Expected `toInt()` |
|---:|---:|
| `1.5f` | `1` |
| `-1.5f` | `-1` |
| `0.5f` | `0` |
| `-0.5f` | `0` |
| `42.99f` | `42` |
| `-42.99f` | `-42` |

This is an implementation choice; the subject does not define negative rounding. Report if it differs, but do not call it a subject violation by itself.

### Copy and const behavior

- Copy construction from a non-const object.
- Copy construction from a `const Fixed`.
- Copy assignment from a non-const object.
- Copy assignment from a `const Fixed`.
- Self-assignment.
- `toFloat()`, `toInt()`, and `operator<<` on a `const Fixed`.

### Stream insertion

Verify exact strings:

| Value | Expected output |
|---:|---:|
| `Fixed(0)` | `0` |
| `Fixed(10)` | `10` |
| `Fixed(1.5f)` | `1.5` |
| `Fixed(-1.5f)` | `-1.5` |
| `Fixed(1.0f / 256.0f)` | `0.00390625` |
| `Fixed(-1.0f / 256.0f)` | `-0.00390625` |
| `Fixed(42.42f)` | `42.4219` |
| `Fixed(1234.4321f)` | `1234.43` |

Verify chaining:

```cpp
std::ostringstream out;
out << Fixed(1) << ' ' << Fixed(2);
// expected: "1 2"
```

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

## 6. ex02 edge-case tests

Create a temporary test harness that includes `Fixed.hpp` and links against `ex02/Fixed.cpp`.

### Comparison operators

Test all six operators with less, equal, greater, and negative values:

- `b > a`
- `a < b`
- `b >= a`
- `a <= b`
- `a == c`
- `a != b`
- equal cases for `>`, `<`, `>=`, `<=`, `==`, `!=`
- negative comparisons such as `Fixed(-1) < Fixed(1)`

### Addition and subtraction

Verify raw values:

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

### Multiplication

| Expression | Expected raw |
|---|---:|
| `Fixed(1.5f) * Fixed(2.0f)` | `768` |
| `Fixed(-1.5f) * Fixed(2.0f)` | `-768` |
| `Fixed(0.5f) * Fixed(0.5f)` | `64` |
| `Fixed(2.5f) * Fixed(4.0f)` | `2560` |
| `Fixed(42.42f) * Fixed(2.0f)` | `21720` |
| `Fixed(42) * Fixed(0)` | `0` |
| `Fixed(42) * Fixed(1)` | `10752` |

### Division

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

The `2 / 3` result is `170` because the current implementation truncates. Verify the actual behavior and report it.

### Const arithmetic

Verify these compile and produce correct raw values:

| Expression | Expected raw |
|---|---:|
| `const 1.5f + const 2.0f` | `896` |
| `const 1.5f - const 2.0f` | `-128` |
| `const 1.5f * const 2.0f` | `768` |
| `const 1.5f / const 2.0f` | `192` |

### Increment and decrement

Verify:

- Prefix increment returns the new value and updates the object.
- Postfix increment returns the old value and updates the object.
- Prefix decrement returns the new value and updates the object.
- Postfix decrement returns the old value and updates the object.
- Increment from `0` gives raw `1`.
- Decrement from `0` gives raw `-1`.
- Increment from `-1` gives raw `-255`.
- Decrement from `-1` gives raw `-256`.
- Crossing zero works in both directions.
- Epsilon is `1 / 256 = 0.00390625`.
- `1 + epsilon > 1`.
- `++one` after `Fixed one(1)` gives raw `257`.

### `min` and `max`

Verify all four overloads:

- Non-const `min(Fixed&, Fixed&)` returns a reference to the smaller object.
- Non-const `max(Fixed&, Fixed&)` returns a reference to the larger object.
- Const `min(Fixed const&, Fixed const&)` returns a const reference to the smaller object.
- Const `max(Fixed const&, Fixed const&)` returns a const reference to the larger object.
- Modifying the non-const returned reference modifies the original object.
- Equal values return a valid reference to one of the objects.
- Negative values work.
- Mixed constness works, for example `Fixed a; Fixed const b; Fixed::max(a, b);`.

### Assignment and stream insertion

- Chained assignment: `a = b = c;`
- Self-assignment: `a = a;`
- Stream insertion of arithmetic results:
  - `1.5f + 2.25f` → `3.75`
  - `1.5f - 2.25f` → `-0.75`
  - `1.5f * 2.0f` → `3`
  - `3.0f / 1.5f` → `2`

### Division by zero

The subject says a crash is acceptable. Verify that:

```cpp
Fixed a(1);
Fixed b(0);
Fixed c = a / b;
```

terminates with a nonzero exit status. Do not treat the crash as a failure.

Run it carefully so it does not stop your test script:

```bash
set +e
./divzero
status=$?
set -e
if [ "$status" -eq 0 ]; then
    echo "FAIL: division by zero did not crash"
else
    echo "PASS: division by zero crashed with status $status"
fi
```

---

## 7. Memory and undefined-behavior testing

Run leak and memory-error checks on:

- Each subject `main` executable.
- Each custom test harness.

Use as many of these as are available on the Linux machine:

### Valgrind

```bash
valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 ./fixed
```

Repeat for all test harnesses.

### AddressSanitizer and UndefinedBehaviorSanitizer

Compile a separate sanitizer build:

```bash
c++ -Wall -Wextra -Werror -std=c++98 -g -fsanitize=address,undefined -fno-omit-frame-pointer \
    main.cpp Fixed.cpp -o fixed_san
```

Run all tests under the sanitizer build. Report any sanitizer output.

### Runtime checks

If available, also compile with:

```bash
-D_GLIBCXX_DEBUG
```

and rerun the test harnesses.

The project code contains no dynamic allocation, so a clean leak result is expected. Still, run the checks and report the actual result.

---

## 8. Static analysis and strictness

Run these checks:

- Compile each exercise with `-Wall -Wextra -Werror -std=c++98`.
- If `clang++` is available, compile with:

```bash
clang++ -Wall -Wextra -Werror -std=c++98 -pedantic
```

- If `cppcheck` is available, run it on `ex00`, `ex01`, and `ex02`.
- If `clang-tidy` is available, run it if it can parse C++98 code.
- Confirm no function implementations are in headers.
- Confirm all headers are self-contained.
- Confirm include guards work.
- Confirm no forbidden symbols or libraries are present.
- Confirm no `new` or `delete` in project code.
- Confirm no STL containers or algorithms are used.

Report tools that are unavailable instead of skipping them silently.

---

## 9. Final report format

Use this structure:

```text
# CPP02 Linux Test Report

## Environment
- OS:
- Compiler and version:
- make version:
- Valgrind available: yes/no
- ASan/UBSan available: yes/no
- Other tools:

## Passed
- Build:
- Subject mains:
- ex00:
- ex01:
- ex02:
- Leak/memory checks:
- Static checks:

## Failed
- None, or list each failure with:
  - Test name
  - Command
  - Expected
  - Actual
  - Whether it is a code bug or a test-expectation issue

## Could not test
- Tool or environment limitation
- Why
- What was used instead

## Source changes
- None, or list files and explain the fix

## Final verdict
- Ready to submit: yes/no
```

Do not claim a test passed unless you actually ran it. If a tool is missing, say so explicitly.

---

## 10. Important behavior notes

These are intentional in the current implementation:

- `_fractionalBits` is `8`, so the scale is `256`.
- `toInt()` uses integer division, so negative values truncate toward zero.
- Multiplication and division use raw integer math and truncate toward zero.
- Division by zero is allowed to crash.
- `min` and `max` return references to existing objects.
- The private raw constructor is only an internal helper for exact arithmetic results.
- `Point` and BSP are not part of this project anymore.

If a test result disagrees with these notes, report it as a behavior difference and investigate before changing anything.
