# Exercise Session 7, Homework

Do these after Exercises 1-3, in [`instructions.md`](instructions.md). Write answers in the
`_Answer:_` blocks. Commit this file and your `.cpp` file.

Both exercises use one starter, [`code/fraction_unary.cpp`](code/fraction_unary.cpp). It
has the `Fraction` class from Exercise 3, without `+=`, `+` and `*`. It has a non-member
`operator==`, as an example. You need no hardware. The Serial Monitor shows the output.

---

## Exercise 4: Unary operators

**Goal:** Add `-`, `++` and `--` to `Fraction`, in the prefix and postfix forms.

In `main()`, `f` is a `Fraction`: `Fraction f {3, 4};`.

A unary member operator has no parameter: `Fraction operator-() const`.

- Prefix `++f`: `Fraction& operator++()`. Returns `*this`.
- Postfix `f++`: `const Fraction operator++(int)`. The `int` is a dummy, never used. It
  copies `*this`, calls `++(*this)` and returns the copy.

Adding 1 to `a/b` gives `(a + b)/b`.

### Instructions

1. Create a project `fraction_unary`. Copy in
   [`code/fraction_unary.cpp`](code/fraction_unary.cpp).
2. Fill in TODO 1. `operator-` is `const`: `-f` gives a new `Fraction` and leaves `f` as
   it is.
3. Read the prefix `++`. Fill in TODO 2: the prefix `--`, the same way.
4. Read the postfix `++`. Fill in TODO 3: the postfix `--`, the same way.
5. Fill in TODO 4. Open the Serial Monitor, build and run. Fill in the table.

| Line | Your output |
|---|---|
| `-f`, then `f` | -3/4, then 3/4 |
| `++f`, then `f` | 7/4, then 7/4 |
| `f++`, then `f` | 7/4, then 11/4 |
| `--f`, then `f` | 7/4, then 7/4 |
| `f--`, then `f` | 7/4, then 3/4 |

### Checklist

- [x] TODO 1-4 filled in; the table filled in
- [x] `-f` leaves `f` as it is
- [x] The postfix forms use the prefix forms

**Why does `f++` show the old value? Why must postfix return a copy, not a reference?**

> _Answer:_
> Postfix copies `*this` first, then adds 1 to the object, and returns the copy. So the
> expression `f++` has the old value (7/4), while `f` itself is already 11/4.
> It can't return a reference to `*this`, because that already has the new value. And it can't
> return a reference to `copy`, because `copy` is a local variable that is destroyed when the
> function ends: the reference would dangle. So it returns the copy by value.

**Why is `operator-` `const`, but `operator++` is not?**

> _Answer:_
> `-f` only reads `f` and returns a new `Fraction`, so it can promise not to change the
> object. That also makes it work on a `const Fraction`. `++f` changes `numerator_` of the
> object itself. In a `const` member function that would be a compile error.

**Add `show("f   = ", Fraction {1, 0});` and run. What do you get? Why does `reduce()` not
stop it? How could the constructor protect the class?**

> _Answer:_
> It prints `f   = 1/0`: no error, just an invalid fraction. `reduce()` divides by `gcd(1,
> 0)`, which is 1, so nothing changes and it never checks for 0. (`Fraction {0, 0}` is worse:
> `gcd(0, 0)` is 0, so `reduce()` itself divides by 0.)
> The constructor should check `denominator` before it calls `reduce()`, and refuse 0: throw
> `std::invalid_argument`, or, as exceptions are off by default in the Pico SDK, stop with
> `hard_assert(denominator != 0)`. Then a `Fraction` with denominator 0 can never exist, and
> no other function has to check.

**Attached file(s):**

> _Filename:_ `code/fraction_unary.cpp`

*Read more (optional): Beginning C++17, Chapter 12 ("Overloading Unary Operators",
"Overloading the Increment and Decrement Operators").*

---

## Exercise 5: Print with `<<`

**Goal:** Print a `Fraction` with `std::cout << f`.

The left operand is `std::cout`, so `operator<<` must be a non-member:

```cpp
std::ostream& operator<<(std::ostream& stream, const Fraction& fraction);
```

It uses the public `numerator()` and `denominator()`, like the non-member `operator==` in
the starter.

### Instructions

1. Keep working in `fraction_unary.cpp`.
2. Fill in TODO 5. Write it like `operator==` above it. Write into `stream`, not into
   `std::cout`. Return `stream`.
3. Fill in TODO 6. Build and run.
4. In `show()`, replace `fraction.print()` with `<<`. Then delete `print()` from the class.
   Build and run. The output must not change.

### Checklist

- [x] TODO 5 and 6 filled in
- [x] `show()` uses `<<`; `print()` is gone
- [x] Same output as before

**Change `operator<<` to return `void` and build. What is the error for TODO 6? Why?
Then change it back.**

> _Answer:_
> `error: invalid operands of types 'void' and 'const char [8]' to binary 'operator<<'`.
> `<<` runs from left to right: `((std::cout << "f = ") << f) << ", -f = "`. Each `<<` needs
> the stream on its left, and gets it from the one before. If `std::cout << f` returns `void`,
> the next `<<` has nothing to write to. Returning `stream` is what makes chaining work.
> `show()` fails too, because it writes `<< std::endl` after the fraction.

**Why does `operator<<` write into `stream`, not into `std::cout`?**

> _Answer:_
> `stream` is whatever is on the left of `<<`. With `std::cout << f` it is `std::cout`, but it
> can be any `std::ostream`, like a `std::ostringstream` (text in memory) or a file. If the
> function wrote into `std::cout`, then `text << f` would print to the Serial Monitor and
> leave `text` empty.

**Attached file(s):**

> _Filename:_ `code/fraction_unary.cpp`

---

*Read more (optional): Beginning C++17, Chapter 12 ("Overloading the << Operator for
Output Streams", "Member vs. Nonmember Functions").*
