# CPP02 — The Friendly Walkthrough

> I removed `ex03/` as requested. This guide covers **ex00, ex01, and ex02** only.

This module looks like “make a number class,” but it is really three lessons stacked on top of each other:

1. **ex00** teaches you how a C++ object is born, copied, assigned, and destroyed.
2. **ex01** teaches you how to store a real number inside an integer and convert it back.
3. **ex02** teaches you how to make your class behave like a real numeric type with operators.

Once you see that stack, the whole project becomes much less mysterious.

---

## The one idea that makes everything click

A fixed-point number is just an **integer with a secret scale factor**.

We store the number multiplied by `256`, because the subject fixes the number of fractional bits to `8`:

```text
2^8 = 256
```

So the raw integer is:

```text
raw = real_value * 256
```

And the real value is:

```text
real_value = raw / 256
```

A few examples:

| Real value | Raw bits stored in `_rawBits` |
|---:|---:|
| `0` | `0` |
| `1` | `256` |
| `1.5` | `384` |
| `0.5` | `128` |
| `0.00390625` | `1` |

That last row is important: `1 / 256 = 0.00390625`. That is the smallest positive value this class can represent. It is the “epsilon” the subject talks about in ex02.

Why do this at all?

- Integers are fast and exact, but they cannot store fractions.
- Floating-point numbers can store fractions, but they are approximate and can be slower.
- Fixed-point gives you a middle ground: fractional precision, but stored as an integer.

The whole project is basically: **store raw bits, then teach C++ how to treat those raw bits like a number.**

---

## How the three exercises connect

Here is the mental map:

```text
ex00:  raw storage + object lifecycle
          |
          v
ex01:  convert raw bits to/from int and float, and print them
          |
          v
ex02:  compare, add, subtract, multiply, divide, increment, decrement
```

Another way to say it:

- **ex00** gives the object a body.
- **ex01** gives it a voice.
- **ex02** gives it behavior.

Do not think of them as three unrelated assignments. ex01 literally adds to ex00, and ex02 literally adds to ex01.

---

# ex00 — My First Class in Orthodox Canonical Form

## What this exercise is really teaching

This exercise is not really about fixed-point numbers yet. It is about **the lifecycle of a C++ object**.

The subject forces you to write the four “Orthodox Canonical Form” functions:

1. Default constructor
2. Copy constructor
3. Copy assignment operator
4. Destructor

Even though this class does not allocate memory, the point is to build the habit now. Later, when classes do allocate memory, the same four functions will decide whether your program works or leaks.

The class also stores:

- `_rawBits`: the integer that holds the scaled value.
- `_fractionalBits`: a shared constant saying the scale is 8 bits.

At this stage the value is always `0`, but the storage and lifecycle are already correct.

---

## ex00 — The class skeleton

```cpp
#ifndef FIXED_HPP
# define FIXED_HPP

class Fixed
{
public:
	Fixed(void);
	Fixed(Fixed const &src);
	~Fixed(void);

	Fixed	&operator=(Fixed const &rhs);

	int		getRawBits(void) const;
	void	setRawBits(int const raw);

private:
	int					_rawBits;
	static const int	_fractionalBits = 8;
};

#endif
```

### What each part means

- `#ifndef FIXED_HPP` / `#define FIXED_HPP` / `#endif` is the **include guard**. If the header is included twice in one translation unit, the second inclusion is skipped. Without this, you can get duplicate definitions and a grade of 0.
- `Fixed(void);` is the **default constructor**. It runs when you write `Fixed a;`.
- `Fixed(Fixed const &src);` is the **copy constructor**. It runs when you create a new object from an existing one, like `Fixed b(a);` or `Fixed b = a;`.
- `~Fixed(void);` is the **destructor**. It runs automatically when the object dies.
- `Fixed &operator=(Fixed const &rhs);` is the **copy assignment operator**. It runs when both objects already exist, like `c = b;`.
- `int getRawBits(void) const;` returns the stored raw integer. The trailing `const` means “this function does not modify the object,” so it can be called on `Fixed const` objects.
- `void setRawBits(int const raw);` changes the stored raw integer. It is not `const` because it modifies the object.
- `_rawBits` is `private`, so outside code must use the public functions.
- `_fractionalBits` is `static const int`. “Static” means there is one shared value for the whole class, not one copy per object. “Const” means it cannot change. The subject requires it to be `8`.

> **If the evaluator asks:** “Why is `_fractionalBits` static?”
>
> Because the number of fractional bits is a property of the *type*, not of each individual number. Every `Fixed` object uses the same scale of 256. Making it `static` avoids storing the same `8` inside every object.

> **If the evaluator asks:** “Why is `_rawBits` private?”
>
> Encapsulation. The class decides how the value is stored. Outside code should go through the public interface instead of poking the internal representation directly.

---

## ex00 — Constructors, assignment, and destructor

```cpp
#include "Fixed.hpp"

#include <iostream>

const int Fixed::_fractionalBits;

Fixed::Fixed(void) : _rawBits(0)
{
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(Fixed const &src) : _rawBits(src._rawBits)
{
	std::cout << "Copy constructor called" << std::endl;
}

Fixed::~Fixed(void)
{
	std::cout << "Destructor called" << std::endl;
}

Fixed	&Fixed::operator=(Fixed const &rhs)
{
	std::cout << "Copy assignment operator called" << std::endl;
	if (this != &rhs)
		_rawBits = rhs._rawBits;
	return (*this);
}
```

### What is happening here

`const int Fixed::_fractionalBits;` is the out-of-class definition of the static member. The `= 8` lives in the header; this line gives the variable its storage. In C++98, a static const integral member usually needs this definition if it is used in a way that requires an address or storage.

The default constructor:

```cpp
Fixed::Fixed(void) : _rawBits(0)
```

uses an **initializer list**. `_rawBits` is initialized to `0` before the constructor body runs. This is the clean C++ way to initialize members.

The copy constructor:

```cpp
Fixed::Fixed(Fixed const &src) : _rawBits(src._rawBits)
```

takes the source by **const reference**. Why a reference? So we do not make an unnecessary copy just to make a copy. Why `const`? So we can copy from `const` objects too.

The destructor prints a message. It does not need to free anything because there is no `new` in this class. It exists because the subject requires the Orthodox Canonical Form, and because it lets you see the object lifecycle in the output.

The assignment operator:

```cpp
if (this != &rhs)
	_rawBits = rhs._rawBits;
return (*this);
```

- `this` is a pointer to the current object.
- `&rhs` is the address of the right-hand object.
- The `if` protects against self-assignment, like `a = a`.
- It returns `*this` by reference so assignments can chain: `a = b = c;`.

> **If the evaluator asks:** “What is the difference between the copy constructor and the copy assignment operator?”
>
> The copy constructor creates a **new object** from an existing one. The copy assignment operator modifies an **already existing object**. `Fixed b(a);` uses the copy constructor. `c = b;` uses copy assignment.

> **If the evaluator asks:** “What happens with `Fixed c = b;`?”
>
> That is still the copy constructor, not assignment. The `=` in a declaration is initialization, not the assignment operator. This is a classic C++ trap.

> **If the evaluator asks:** “Why return `Fixed &` from `operator=`?”
>
> So the result is the object itself, not a copy, and so chained assignments work. Returning `void` would prevent `a = b = c;`. Returning `Fixed` by value would make an unnecessary copy.

> **If the evaluator asks:** “What if you remove the `this != &rhs` check?”
>
> For this simple `int` member, self-assignment still works because `_rawBits = _rawBits` is harmless. But the check is good practice and becomes important when a class manages dynamic memory.

---

## ex00 — getters and setters

```cpp
int	Fixed::getRawBits(void) const
{
	std::cout << "getRawBits member function called" << std::endl;
	return (_rawBits);
}

void	Fixed::setRawBits(int const raw)
{
	_rawBits = raw;
}
```

`getRawBits` is `const` because reading the value does not change the object. The subject’s example expects the message `getRawBits member function called`, so we print it.

`setRawBits` simply stores a new raw integer. The subject does not require a message here, so we keep it quiet. If you add a print, it is not wrong, but it is extra output that the subject never asked for.

> **If the evaluator asks:** “What is a raw bit?”
>
> It is the internal integer representation. For example, the real value `1.5` is stored as `384`, because `1.5 * 256 = 384`. `getRawBits()` returns that `384`.

> **If the evaluator asks:** “Why is `getRawBits` const but `setRawBits` not const?”
>
> A getter only reads, so it can be `const`. A setter modifies the object, so it cannot be `const`.

---

## ex00 — The test main

```cpp
#include <iostream>

#include "Fixed.hpp"

int	main(void)
{
	Fixed	a;
	Fixed	b(a);
	Fixed	c;

	c = b;

	std::cout << a.getRawBits() << std::endl;
	std::cout << b.getRawBits() << std::endl;
	std::cout << c.getRawBits() << std::endl;

	return (0);
}
```

### Trace it like the computer

- `Fixed a;` calls the **default constructor**.
- `Fixed b(a);` calls the **copy constructor**.
- `Fixed c;` calls the **default constructor**.
- `c = b;` calls the **copy assignment operator**.
- Each `getRawBits()` prints its message and returns `0`.
- At the end, the objects are destroyed in reverse order: `c`, then `b`, then `a`.

Expected shape of the output:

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

> **If the evaluator asks:** “Why are there three destructor messages?”
>
> Because three `Fixed` objects were created: `a`, `b`, and `c`. Every constructed object is destroyed exactly once.

> **If the evaluator asks:** “Why is the assignment message after the second default constructor?”
>
> Because `Fixed c;` must exist before `c = b;` can assign to it. Construction happens first, assignment second.

---

## ex00 — Makefile

```make
NAME		= fixed
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98
SRCS		= main.cpp Fixed.cpp
OBJS		= $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJS): Fixed.hpp

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
```

### Why this Makefile is shaped this way

- `NAME` is the executable name.
- `CXX` is the C++ compiler command.
- `CXXFLAGS` contains the required flags: `-Wall -Wextra -Werror` and C++98 mode.
- `SRCS` lists the source files.
- `OBJS` converts `main.cpp Fixed.cpp` into `main.o Fixed.o` using substitution.
- `all` is the default target.
- `$(NAME): $(OBJS)` links the final executable.
- `%.o: %.cpp` is a pattern rule that compiles any `.cpp` into a `.o`.
- `$(OBJS): Fixed.hpp` makes sure object files rebuild when the header changes.
- `clean` removes object files.
- `fclean` removes object files and the executable.
- `re` does a full rebuild.
- `.PHONY` tells `make` these are commands, not files.

> **If the evaluator asks:** “Why `-std=c++98`?”
>
> Because the subject requires C++98. Modern C++ features are forbidden in these modules.

> **If the evaluator asks:** “Why `-Werror`?”
>
> It turns warnings into errors, so the code must compile cleanly. The subject requires `-Wall -Wextra -Werror`.

> **If the evaluator asks:** “What does `make re` do?”
>
> It runs `fclean` first, then `all`, so it rebuilds everything from scratch.

---

# ex01 — Towards a More Useful Fixed-Point Number Class

## What this exercise is really teaching

ex00 gave you a box that can only hold `0`. ex01 makes the box useful.

You add:

- a constructor from `int`
- a constructor from `float`
- `toFloat()`
- `toInt()`
- `operator<<` so you can print a `Fixed` with `std::cout`

The core skill here is **conversion**:

```text
human value  <-->  raw bits
```

And the second skill is **operator overloading as a free function**. `operator<<` cannot be a normal member function in the way you want, because the left-hand side is `std::cout`, not a `Fixed`.

---

## ex01 — The updated header

```cpp
#ifndef FIXED_HPP
# define FIXED_HPP

# include <ostream>

class Fixed
{
public:
	Fixed(void);
	Fixed(int const value);
	Fixed(float const value);
	Fixed(Fixed const &src);
	~Fixed(void);

	Fixed	&operator=(Fixed const &rhs);

	int		getRawBits(void) const;
	void	setRawBits(int const raw);
	float	toFloat(void) const;
	int		toInt(void) const;

private:
	int					_rawBits;
	static const int	_fractionalBits = 8;
};

std::ostream	&operator<<(std::ostream &out, Fixed const &value);

#endif
```

### What is new

- `Fixed(int const value);` lets you write `Fixed a(10);`.
- `Fixed(float const value);` lets you write `Fixed b(42.42f);`.
- `toFloat()` converts raw bits back to a floating-point value.
- `toInt()` converts raw bits to an integer.
- `operator<<` is declared outside the class. It takes the output stream on the left and the `Fixed` on the right.

Why include `<ostream>` in the header? Because the header mentions `std::ostream`. A header should include everything it needs. If you only include `<iostream>` in `main.cpp`, the header still has to be valid on its own.

Why is `operator<<` not a member? If it were a member, the left operand would have to be a `Fixed`. You would end up writing something like `a << std::cout`, which is backwards. The natural syntax is `std::cout << a`, so the function must be free.

Why not use `friend`? The subject forbids `friend`. We do not need it anyway: `operator<<` can call the public `toFloat()`.

> **If the evaluator asks:** “Why is `operator<<` a free function?”
>
> Because the left operand is `std::ostream`, not `Fixed`. A member function would make `Fixed` the left operand. A free function lets us write `std::cout << fixedValue`.

> **If the evaluator asks:** “Why return `std::ostream &`?”
>
> So output can be chained: `std::cout << a << b << std::endl;`. Each insertion returns the same stream.

> **If the evaluator asks:** “Why take `Fixed const &`?”
>
> To avoid copying the object and to allow printing `const Fixed` values.

---

## ex01 — The int and float constructors

```cpp
Fixed::Fixed(int const value)
	: _rawBits(value * (1 << _fractionalBits))
{
	std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(float const value)
	: _rawBits(static_cast<int>(roundf(value * (1 << _fractionalBits))))
{
	std::cout << "Float constructor called" << std::endl;
}
```

### The int constructor

```cpp
_rawBits(value * (1 << _fractionalBits))
```

`1 << 8` is `256`. So `Fixed(10)` stores `10 * 256 = 2560`. The real value is `2560 / 256 = 10`.

We use multiplication instead of `value << 8` because left-shifting a negative signed integer is undefined behavior in C++. Multiplication is clearer and safer.

### The float constructor

```cpp
static_cast<int>(roundf(value * (1 << _fractionalBits)))
```

`roundf` rounds to the nearest integer. This matters.

For `42.42f`:

```text
42.42 * 256 = 10859.52
roundf(10859.52) = 10860
```

If you truncated instead, you would get `10859`, and the printed value would be slightly different. The subject expects the rounded result.

`static_cast<int>` converts the `float` returned by `roundf` into the integer raw bits.

> **If the evaluator asks:** “Why do we multiply by 256?”
>
> Because the fixed-point scale is `2^8 = 256`. The raw integer stores the real value multiplied by 256.

> **If the evaluator asks:** “Why use `roundf`?”
>
> To convert the floating-point value to the nearest fixed-point representation. Truncation would bias values downward. The subject explicitly allows `roundf` from `<cmath>`.

> **If the evaluator asks:** “Why do we write `42.42f` instead of `42.42`?”
>
> The `f` makes it a `float` literal. Without it, the literal is a `double`, and the compiler may have trouble choosing between the `int` and `float` constructors. The subject examples use the `f` suffix.

> **If the evaluator asks:** “What about overflow?”
>
> The subject does not require overflow handling. The class stores an `int`, so extremely large values can overflow. For the scope of this module, that is acceptable.

---

## ex01 — Converting back

```cpp
float	Fixed::toFloat(void) const
{
	return (static_cast<float>(_rawBits) / (1 << _fractionalBits));
}

int	Fixed::toInt(void) const
{
	return (_rawBits / (1 << _fractionalBits));
}
```

`toFloat()` divides the raw integer by `256`. For example, raw `10860` becomes:

```text
10860 / 256 = 42.421875
```

`toInt()` also divides by `256`, but because both operands are integers, the result is an integer. For raw `10860`:

```text
10860 / 256 = 42
```

The fractional part is discarded.

For negative values, integer division truncates toward zero. So `-42.42` becomes `-42`. That matches the behavior of a normal C++ cast from a negative floating-point value to an integer. The subject does not test negative conversion specifically, but this is a reasonable choice.

> **If the evaluator asks:** “Why does `42.42f` print as `42.4219`?”
>
> Because the stored fixed-point value is not exactly `42.42`. It is the nearest multiple of `1/256`, which is `42.421875`. The default `std::ostream` formatting rounds that to six significant digits: `42.4219`.

> **If the evaluator asks:** “Why does `toInt()` return `42` and not `42.4219`?”
>
> Because `toInt()` intentionally returns an integer. The fractional part is discarded.

> **If the evaluator asks:** “Why is `toFloat()` const?”
>
> It does not modify the object. It only reads `_rawBits`.

---

## ex01 — Printing a Fixed value

```cpp
std::ostream	&operator<<(std::ostream &out, Fixed const &value)
{
	out << value.toFloat();
	return (out);
}
```

This is beautifully small, but it teaches an important lesson: **a free operator can use the public interface of a class.**

We could have made `operator<<` a friend and read `_rawBits` directly, but `friend` is forbidden, and we do not need it. `toFloat()` is public and does exactly what we need.

The function returns `out`, so chaining works.

> **If the evaluator asks:** “Why not access `_rawBits` directly inside `operator<<`?”
>
> Because `_rawBits` is private. A free function cannot access it unless it is a friend, and `friend` is forbidden. Using `toFloat()` is the clean solution.

> **If the evaluator asks:** “What does `std::cout << a << std::endl;` actually call?”
>
> It calls `operator<<(std::cout, a)`, which returns `std::cout`, and then `std::cout << std::endl` runs.

---

## ex01 — The full test main

```cpp
#include <iostream>

#include "Fixed.hpp"

int	main(void)
{
	Fixed		a;
	Fixed const	b(10);
	Fixed const	c(42.42f);
	Fixed const	d(b);

	a = Fixed(1234.4321f);

	std::cout << "a is " << a << std::endl;
	std::cout << "b is " << b << std::endl;
	std::cout << "c is " << c << std::endl;
	std::cout << "d is " << d << std::endl;

	std::cout << "a is " << a.toInt() << " as integer" << std::endl;
	std::cout << "b is " << b.toInt() << " as integer" << std::endl;
	std::cout << "c is " << c.toInt() << " as integer" << std::endl;
	std::cout << "d is " << d.toInt() << " as integer" << std::endl;

	return (0);
}
```

### Trace the constructor messages

- `Fixed a;` → default constructor.
- `Fixed const b(10);` → int constructor.
- `Fixed const c(42.42f);` → float constructor.
- `Fixed const d(b);` → copy constructor.
- `a = Fixed(1234.4321f);` → float constructor creates a temporary, assignment copies it into `a`, then the temporary is destroyed.

That is why the output has a `Destructor called` before the `a is ...` lines: the temporary from the assignment dies at the end of that full expression.

The output values should look like:

```text
a is 1234.43
b is 10
c is 42.4219
d is 10
a is 1234 as integer
b is 10 as integer
c is 42 as integer
d is 10 as integer
```

> **If the evaluator asks:** “Why does `b` print as `10` and not `10.0`?”
>
> Because `std::ostream`’s default formatting removes unnecessary trailing zeros. The stored value is exactly `10`, so it prints as `10`.

> **If the evaluator asks:** “Why does `a` print as `1234.43` when the raw value is not exactly `1234.4321`?”
>
> The float literal is converted to the nearest fixed-point value, and the default output precision rounds the result for display. The internal value is still an integer multiple of `1/256`.

> **If the evaluator asks:** “Why is there a destructor message before the output lines?”
>
> The temporary `Fixed(1234.4321f)` is destroyed at the end of the assignment statement, before the next `std::cout` lines run.

---

## ex01 — Makefile

The Makefile is the same as ex00 except the source list is still `main.cpp Fixed.cpp`. The executable name can stay `fixed`.

```make
NAME		= fixed
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98
SRCS		= main.cpp Fixed.cpp
OBJS		= $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJS): Fixed.hpp

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
```

> **If the evaluator asks:** “Why does the Makefile not list header files in `SRCS`?”
>
> Because headers are not compiled directly. They are included by source files. The dependency line `$(OBJS): Fixed.hpp` makes sure the objects rebuild when the header changes.

---

# ex02 — Now We’re Talking

## What this exercise is really teaching

Now the class becomes a real numeric type. You add:

- 6 comparison operators
- 4 arithmetic operators
- 4 increment/decrement operators
- 4 `min`/`max` overloads

The big lesson is **operator overloading**: you are teaching C++ what `+`, `<`, `++`, and friends mean for your type.

The second lesson is **fixed-point arithmetic**. You cannot just add raw bits for multiplication and division; the scale factor matters.

---

## ex02 — The updated header

```cpp
#ifndef FIXED_HPP
# define FIXED_HPP

# include <ostream>

class Fixed
{
public:
	Fixed(void);
	Fixed(int const value);
	Fixed(float const value);
	Fixed(Fixed const &src);
	~Fixed(void);

	Fixed	&operator=(Fixed const &rhs);

	bool	operator>(Fixed const &rhs) const;
	bool	operator<(Fixed const &rhs) const;
	bool	operator>=(Fixed const &rhs) const;
	bool	operator<=(Fixed const &rhs) const;
	bool	operator==(Fixed const &rhs) const;
	bool	operator!=(Fixed const &rhs) const;

	Fixed	operator+(Fixed const &rhs) const;
	Fixed	operator-(Fixed const &rhs) const;
	Fixed	operator*(Fixed const &rhs) const;
	Fixed	operator/(Fixed const &rhs) const;

	Fixed	&operator++(void);
	Fixed	operator++(int);
	Fixed	&operator--(void);
	Fixed	operator--(int);

	static Fixed		&min(Fixed &a, Fixed &b);
	static Fixed const	&min(Fixed const &a, Fixed const &b);
	static Fixed		&max(Fixed &a, Fixed &b);
	static Fixed const	&max(Fixed const &a, Fixed const &b);

	int		getRawBits(void) const;
	void	setRawBits(int const raw);
	float	toFloat(void) const;
	int		toInt(void) const;

private:
	enum RawTag
	{
		Raw
	};

	int					_rawBits;
	static const int	_fractionalBits = 8;

	Fixed(int rawBits, RawTag tag);
};

std::ostream	&operator<<(std::ostream &out, Fixed const &value);

#endif
```

### Why the return types are what they are

- Comparison operators return `bool`. They are `const` because comparing two numbers does not modify either one.
- Arithmetic operators return `Fixed` **by value**, because the result is a new number. You cannot return a reference to a local variable.
- Prefix `++` and `--` return `Fixed &` because they modify the current object and return it.
- Postfix `++` and `--` return `Fixed` by value because they return the old value, which is a temporary copy.
- `min` and `max` return references because they return one of the existing objects, not a new number.
- `min` and `max` are `static` because they do not need a particular object to be called on. You call them as `Fixed::min(a, b)`.

> **If the evaluator asks:** “Why are there two `min` overloads?”
>
> One takes non-const references and returns a non-const reference, so you can modify the selected object. The other takes const references and returns a const reference, so it works with `const Fixed` objects. Without the const overload, `Fixed::min(constA, constB)` would not compile.

> **If the evaluator asks:** “Why is `operator<` const?”
>
> Because it does not modify the left-hand object. It only reads `_rawBits`. A const member function can be called on both const and non-const objects.

> **If the evaluator asks:** “Why does `operator+` return by value?”
>
> Because `a + b` produces a new number. Returning a reference to a local temporary would be a dangling reference and undefined behavior.

The default constructor, int/float constructors, copy constructor, destructor, assignment operator, `getRawBits`, `setRawBits`, `toFloat`, `toInt`, and `operator<<` are unchanged from ex01. The new ex02 implementation is below, in small batches.

---

## ex02 — The private raw constructor

```cpp
Fixed::Fixed(int rawBits, RawTag tag) : _rawBits(rawBits)
{
	(void)tag;
}
```

This is an internal helper. It lets the arithmetic operators create a result directly from raw bits, without going through a float conversion and without printing an extra constructor message.

The `RawTag` enum exists only to make this constructor a distinct overload. Without it, `Fixed(int, int)` would be awkward and easy to confuse with the public constructors. The tag is unused, so we cast it to `void` to silence the compiler.

This is **not** an extra exercise or a bonus feature. It is just a private implementation detail. The public interface is still exactly what the subject asks for.

> **If the evaluator asks:** “Why did you add a private constructor?”
>
> To construct arithmetic results from raw bits efficiently and exactly. It is private, so it does not change the public API. The alternative would be to default-construct a result and call `setRawBits`, which also works but is noisier and less direct.

> **If the evaluator asks:** “Is adding a private constructor allowed?”
>
> Yes. The subject requires the Orthodox Canonical Form and certain public members, but it does not forbid private helper functions or constructors. ex01 itself adds public constructors beyond ex00.

---

## ex02 — Comparisons

```cpp
bool	Fixed::operator>(Fixed const &rhs) const
{
	return (_rawBits > rhs._rawBits);
}

bool	Fixed::operator<(Fixed const &rhs) const
{
	return (_rawBits < rhs._rawBits);
}

bool	Fixed::operator>=(Fixed const &rhs) const
{
	return (_rawBits >= rhs._rawBits);
}

bool	Fixed::operator<=(Fixed const &rhs) const
{
	return (_rawBits <= rhs._rawBits);
}

bool	Fixed::operator==(Fixed const &rhs) const
{
	return (_rawBits == rhs._rawBits);
}

bool	Fixed::operator!=(Fixed const &rhs) const
{
	return (_rawBits != rhs._rawBits);
}
```

### Why compare raw bits?

Because both numbers use the same scale of 256. Comparing raw integers gives the same ordering as comparing the real values, but it is exact and avoids floating-point conversion.

For example:

```text
1.5  -> 384
1.25 -> 320
```

`384 > 320`, so `1.5 > 1.25`. Same answer, no float involved.

You could implement some operators in terms of others, like `operator>=` as `!(a < b)`, but direct raw comparisons are simple and clear.

> **If the evaluator asks:** “Why not compare `toFloat()` values?”
>
> Because raw integer comparison is exact and cheaper. Converting to float could introduce rounding issues, even if they are unlikely here. The raw representation is the source of truth.

> **If the evaluator asks:** “Can you compare a `Fixed` with an `int` directly?”
>
> With this class, `a > 5` would try to convert `5` to `Fixed` using the int constructor, which is possible because the constructor is not `explicit`. The subject only requires `Fixed`-to-`Fixed` comparisons, so we do not add extra overloads.

---

## ex02 — Addition and subtraction

```cpp
Fixed	Fixed::operator+(Fixed const &rhs) const
{
	return (Fixed(_rawBits + rhs._rawBits, Raw));
}

Fixed	Fixed::operator-(Fixed const &rhs) const
{
	return (Fixed(_rawBits - rhs._rawBits, Raw));
}
```

This is the easy part. Since both values have the same scale:

```text
raw(a + b) = raw(a) + raw(b)
raw(a - b) = raw(a) - raw(b)
```

Example:

```text
1.5  -> 384
2.25 -> 576
1.5 + 2.25 = 3.75
384 + 576 = 960
960 / 256 = 3.75
```

The private raw constructor stores `960` directly, so no extra scaling happens.

> **If the evaluator asks:** “Why do addition and subtraction not need a division by 256?”
>
> Because both operands are already scaled by the same factor. Adding two scaled values keeps the same scale. Multiplication and division are different because the scale would otherwise be applied twice.

---

## ex02 — Multiplication

```cpp
Fixed	Fixed::operator*(Fixed const &rhs) const
{
	long const	product = static_cast<long>(_rawBits)
		* static_cast<long>(rhs._rawBits);

	return (Fixed(static_cast<int>(product / (1 << _fractionalBits)), Raw));
}
```

Here is the math:

```text
a = rawA / 256
b = rawB / 256
a * b = (rawA * rawB) / (256 * 256)
```

We want the result to be stored as a raw value:

```text
rawResult = (a * b) * 256
          = (rawA * rawB) / 256
```

So we multiply the raw integers and then divide by `256` once.

Example:

```text
1.5  -> 384
2.0  -> 512
384 * 512 = 196608
196608 / 256 = 768
768 / 256 = 3.0
```

The `long` intermediate gives more room than `int` before the division. On the 42 Linux environment, `long` is wider than `int`, which helps avoid overflow for reasonable values.

> **If the evaluator asks:** “Why divide by 256 after multiplying?”
>
> Because each operand contributes a factor of 256 to the raw representation. Multiplying two raw values gives a scale of `256 * 256`. Dividing by 256 brings it back to a single scale of 256.

> **If the evaluator asks:** “Why use `long`?”
>
> The product of two `int` raw values can be larger than an `int`. Using a wider intermediate type reduces the chance of overflow before the division.

> **If the evaluator asks:** “Why not use `toFloat() * toFloat()`?”
>
> It would work, but it goes through floating-point conversion and back. The raw-integer version is more direct and keeps the fixed-point arithmetic in the fixed-point domain. It also avoids creating extra constructor messages.

---

## ex02 — Division

```cpp
Fixed	Fixed::operator/(Fixed const &rhs) const
{
	long const	scaled = static_cast<long>(_rawBits)
		* (1 << _fractionalBits);

	return (Fixed(static_cast<int>(scaled / rhs._rawBits), Raw));
}
```

The math:

```text
a / b = (rawA / 256) / (rawB / 256)
      = rawA / rawB
```

But we want the result as a raw value, so multiply by 256:

```text
rawResult = (rawA / rawB) * 256
          = (rawA * 256) / rawB
```

Example:

```text
3.0 -> 768
1.5 -> 384
768 * 256 = 196608
196608 / 384 = 512
512 / 256 = 2.0
```

Division by zero is not handled. The subject explicitly says it is acceptable for the program to crash in that case. Do not add a special case unless you want to; it is not required.

> **If the evaluator asks:** “Why multiply by 256 before dividing?”
>
> Because the raw values are scaled. To get a raw result with the correct scale, you multiply the numerator by 256 before dividing by the other raw value.

> **If the evaluator asks:** “What happens if you divide by zero?”
>
> The program crashes. The subject says that is acceptable.

> **If the evaluator asks:** “Is the result rounded or truncated?”
>
> Integer division truncates toward zero. The subject does not specify a rounding rule for division, so truncation is acceptable. The important thing is that the scale is correct.

---

## ex02 — Pre-increment and post-increment

```cpp
Fixed	&Fixed::operator++(void)
{
	++_rawBits;
	return (*this);
}

Fixed	Fixed::operator++(int)
{
	Fixed	tmp(*this);

	++(*this);
	return (tmp);
}
```

The smallest representable positive value is `1` raw bit:

```text
1 / 256 = 0.00390625
```

So incrementing means adding `1` to `_rawBits`.

### Prefix: `++a`

`++a` increments the object first, then returns a reference to the updated object. That is why `std::cout << ++a` prints the new value.

### Postfix: `a++`

`a++` must return the old value, but still increment the object. So it:

1. copies the current object into `tmp`,
2. increments the real object,
3. returns `tmp` by value.

That is why `std::cout << a++` prints the old value, and why the object is newer afterward.

> **If the evaluator asks:** “Why does postfix return by value?”
>
> Because it returns the old value, which no longer exists in the object after the increment. It has to return a copy. Returning a reference to `tmp` would be a dangling reference.

> **If the evaluator asks:** “Why does prefix return a reference?”
>
> Because it returns the object itself after modification. No copy is needed.

> **If the evaluator asks:** “What is the smallest epsilon?”
>
> `1 / 256 = 0.00390625`. It is one raw bit.

> **If the evaluator asks:** “Why is `1 + epsilon > 1`?”
>
> Because the next representable value after `1` is `1 + 1/256`. There is no representable value in between.

---

## ex02 — Pre-decrement and post-decrement

```cpp
Fixed	&Fixed::operator--(void)
{
	--_rawBits;
	return (*this);
}

Fixed	Fixed::operator--(int)
{
	Fixed	tmp(*this);

	--(*this);
	return (tmp);
}
```

Exactly the same logic as increment, but subtracting one raw bit.

> **If the evaluator asks:** “Why are the postfix operators implemented with a copy?”
>
> Because they must return the value before the change. The copy preserves the old state while the original object is updated.

---

## ex02 — min and max

```cpp
Fixed	&Fixed::min(Fixed &a, Fixed &b)
{
	return ((a < b) ? a : b);
}

Fixed const	&Fixed::min(Fixed const &a, Fixed const &b)
{
	return ((a < b) ? a : b);
}

Fixed	&Fixed::max(Fixed &a, Fixed &b)
{
	return ((a > b) ? a : b);
}

Fixed const	&Fixed::max(Fixed const &a, Fixed const &b)
{
	return ((a > b) ? a : b);
}
```

These return a reference to one of the existing objects, not a new number.

Why two versions?

- The non-const version accepts non-const objects and returns a non-const reference, so the caller can modify the selected object.
- The const version accepts const objects and returns a const reference, so it works with `const Fixed` values.

If both objects are equal, our implementation returns `b` for `min` and `b` for `max` because the comparison is false and the ternary picks the second operand. That is fine; the subject does not specify a tie-breaker.

> **If the evaluator asks:** “Why are `min` and `max` static?”
>
> Because they compare two objects passed as parameters. They do not need to be called on a particular object. `Fixed::min(a, b)` makes that clear.

> **If the evaluator asks:** “Why return a reference?”
>
> Because the function returns one of the existing objects. Returning by value would create a copy, and modifying the returned value would not affect the original.

> **If the evaluator asks:** “Can you call `Fixed::max(a, b)` when `b` is const?”
>
> Yes, the const overload is selected. The non-const overload cannot bind a const object to a non-const reference, so overload resolution picks the const version.

---

## ex02 — The test main

```cpp
#include <iostream>

#include "Fixed.hpp"

int	main(void)
{
	Fixed		a;
	Fixed const	b(Fixed(5.05f) * Fixed(2));

	std::cout << a << std::endl;
	std::cout << ++a << std::endl;
	std::cout << a << std::endl;
	std::cout << a++ << std::endl;
	std::cout << a << std::endl;
	std::cout << b << std::endl;
	std::cout << Fixed::max(a, b) << std::endl;

	return (0);
}
```

### Trace the important values

- `a` starts at `0`.
- `++a` adds one raw bit, so `a` becomes `1/256 = 0.00390625`, and the pre-increment prints the new value.
- The next line prints `a`, which is still `0.00390625`.
- `a++` prints the old value `0.00390625`, then increments `a` to `2/256 = 0.0078125`.
- The next line prints the new `a`, which is `0.0078125`.
- `b` is `Fixed(5.05f) * Fixed(2)`, which works out to about `10.1016`.
- `Fixed::max(a, b)` returns `b`, so it prints `10.1016`.

Expected values:

```text
0
0.00390625
0.00390625
0.00390625
0.0078125
10.1016
10.1016
```

> **If the evaluator asks:** “Why does the first `++a` line print `0.00390625`?”
>
> Because prefix increment updates `a` before the value is sent to `std::cout`.

> **If the evaluator asks:** “Why does `a++` print `0.00390625` but the next line prints `0.0078125`?”
>
> Because postfix increment returns the old value first, then updates the object. The old value is printed, and the next line shows the updated object.

> **If the evaluator asks:** “Why is `b` `10.1016`?”
>
> `5.05f` is stored as the nearest fixed-point value, multiplied by `2`, and printed with the default stream precision. The exact internal value is a multiple of `1/256`, and the output rounds it for display.

> **If the evaluator asks:** “Which `max` overload is used?”
>
> `b` is const, so the non-const overload cannot accept it. The const overload is chosen.

---

## ex02 — Makefile

Again, the Makefile is the same structure:

```make
NAME		= fixed
CXX			= c++
CXXFLAGS	= -Wall -Wextra -Werror -std=c++98
SRCS		= main.cpp Fixed.cpp
OBJS		= $(SRCS:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJS): Fixed.hpp

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
```

> **If the evaluator asks:** “Why does `make` not rebuild everything every time?”
>
> Because `make` compares timestamps. If the object files are newer than their sources and headers, they are up to date. That is why the header dependency line matters.

---

# The mental model to keep

If you remember only one thing, remember this table:

| Real value | Raw bits |
|---:|---:|
| `0` | `0` |
| `1` | `256` |
| `1.5` | `384` |
| `0.5` | `128` |
| `1/256` | `1` |

Then remember the four arithmetic rules:

```text
raw(a + b) = raw(a) + raw(b)
raw(a - b) = raw(a) - raw(b)
raw(a * b) = raw(a) * raw(b) / 256
raw(a / b) = raw(a) * 256 / raw(b)
```

And remember the lifecycle rules:

```text
Fixed a;          -> default constructor
Fixed b(a);       -> copy constructor
Fixed b = a;      -> copy constructor
c = b;            -> copy assignment
end of scope      -> destructor
```

If you can explain those three blocks — the scale table, the arithmetic formulas, and the constructor/assignment distinction — you can handle almost any evaluation question about this project.

The project is not really about memorizing code. It is about being able to say:

> “We store the number as an integer scaled by 256. ex00 builds the object lifecycle, ex01 converts between raw bits and human-readable values, and ex02 overloads operators so the class behaves like a numeric type. The tricky parts are the scale factor in multiplication/division and the difference between copy construction and copy assignment.”

That is the whole flow.
