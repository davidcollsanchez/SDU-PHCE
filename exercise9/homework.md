# Exercise Session 9, Homework

Do these after Exercises 1-3, in [`instructions.md`](instructions.md). Write answers in the
`_Answer:_` blocks. Commit this file and your `.cpp` files.

You need no hardware. The Serial Monitor shows the output.

---

## Exercise 4: An average for any type

**Goal:** Write one function template that gives the average of three values of any
number type.

The starter is [`code/average.cpp`](code/average.cpp).

### Instructions

1. Create a project `average`. Copy in [`code/average.cpp`](code/average.cpp).
2. Fill in TODO 1. A function template starts with `template <typename T>`. Then `T` is
   used like a type.
3. Fill in TODO 2. Open the Serial Monitor, build and run. Fill in the first column.
4. Change the return type of `average()` from `double` to `T`. Build and run. Fill in the
   second column. Put `double` back.
5. Fill in TODO 3 with `average(1, 2.5, 3)`. Build and read the error. Then name the type
   yourself: `average<double>(1, 2.5, 3)`. Build and run.

| Call | Returns `double` | Returns `T` |
|---|---|---|
| `average(2, 4, 7)` | 4.33333 | 4 |
| `average(2.5, 4.5, 6.5)` | 4.5 | 4.5 |

### Checklist

- [x] TODO 1-3 filled in; table filled in
- [x] Error read (step 5)
- [x] The return type is `double` again

**What is `T` in `average(2, 4, 7)`? In `average(2.5, 4.5, 6.5)`? Who picks it? How many
functions does the compiler make from the template in step 3?**

> _Answer:_
> In `average(2, 4, 7)` `T` is `int`. In `average(2.5, 4.5, 6.5)` `T` is `double`. The compiler picks it
> when the program is built, from the types of the arguments (template argument deduction).
> In step 3 it makes two functions: `average<int>(int, int, int)` and `average<double>(double, double,
> double)`. Each new `T` makes one new function; a second call with ints would use `average<int>` again.

**Why does `average()` return `double` and not `T`? What happened in step 4?**

> _Answer:_
> The average of whole numbers is often not whole: (2 + 4 + 7) / 3 = 13 / 3 = 4.333. `COUNT` is a
> `double`, so the division gives 4.33333. Returned as `double`, it stays 4.33333.
> In step 4 the return type was `T`, so for `average<int>` it was `int`: 4.33333 was converted back to
> `int` and the fraction was cut off, 4. For doubles nothing changed, 4.5. The compiler gives no warning
> by default; with `-Wconversion` it says `conversion from 'double' to 'int' may change value`.

**What was the error in step 5? Why does `average<double>(1, 2.5, 3)` build?**

> _Answer:_
> `average.cpp: error: no matching function for call to 'average(int, double, int)'`, with the note
> `deduced conflicting types for parameter 'T' ('int' and 'double')`.
> All three parameters have the same type `T`. From `1` the compiler gets `int`, from `2.5` `double`. `T`
> can't be both, and while it deduces it doesn't convert, so no function fits.
> `average<double>(1, 2.5, 3)` names `T` itself. Nothing is deduced: the function is `average<double>(double,
> double, double)`, and `1` and `3` are converted to `double` like for a normal function. It prints 2.16667.

**Which types work as `T`? What must a type be able to do?**

> _Answer:_
> Every number type: `int`, `unsigned`, `std::uint8_t`, `std::int16_t`, `long`, `float`, `double`, also
> `char`. A class works too, if it can do what the body does.
> `T` must be able to:
> - be copied (the values are passed by value),
> - be added: `a + b + c` needs `+` for two `T`s,
> - divide the sum by a `double` (`/ COUNT`), with a result that can be returned as a `double`.
> `std::string` has `+` but no `/ double`, so `average(std::string, ...)` gives a compile error inside the
> template. The compiler checks this for each `T` when it makes the function.

**Attached file(s):**

> _Filename:_ `code/average.cpp`

*Read more (optional): Beginning C++17, Chapter 9 ("Function Templates", "Creating
Instances of a Function Template", "Template Type Parameters", "Explicit Template
Arguments"). Real-Time C++, Sect. 5.1 ("Template Functions"), pp. 85-87.*

---

## Exercise 5: Devices without `virtual`

**Goal:** Build `Device`, `Buzzer` and `Button` from Session 8 again with a class
template, and compare with the `virtual` version.

The starter is [`code/devices_static.cpp`](code/devices_static.cpp). `Device` is now a
class template, `Device<Derived>`. `Buzzer` derives from `Device<Buzzer>`:

- `name()`: only in `Device<Derived>`. `Buzzer` inherits it.
- `describe()`: in both, like in Session 8.
- `self_test()`: only in `Device<Derived>`. It calls `run_self_test()` of `Derived`.
- `run_self_test()`: only in `Buzzer`.

### Instructions

1. Create a project `devices_static`. Copy in
   [`code/devices_static.cpp`](code/devices_static.cpp).
2. Open your `devices.cpp` from Session 8 next to it. Find what happened to `virtual` and
   `override`.
3. Fill in TODO 1: a class `Button`, like `Buzzer`.
4. Read the function template `check()`. Fill in TODO 2 and 3.
5. Open the Serial Monitor, build and run. Fill in the table.
6. Copy the line that prints `sizeof(Buzzer)` into `main()` of your Session 8
   `devices.cpp`. Build and run that project. Write down both sizes.

| Line | On the object | Through `check()` |
|---|---|---|
| `buzzer` `describe()` | makes a sound | a device |
| `buzzer` `self_test()` | beep | beep |
| `button` `describe()` | reads a press | a device |
| `button` `self_test()` | press me | press me |

| | Session 8, `virtual` | Session 9, class template |
|---|---|---|
| `sizeof(Buzzer)` (bytes) | 28 | 24 |

### Checklist

- [x] TODO 1-3 filled in; both tables filled in
- [x] Session 8 size measured (step 6)

**Compare the first table with your "With `virtual`" table from Session 8. What is the
same? What does the work of `virtual` here?**

> _Answer:_
> The first table is the same as the "With `virtual`" table of Session 8, row by row. On the object,
> each class uses its own functions. Through `check()`, `describe()` gives the base version ("a
> device"), and `self_test()` gives the real object's version ("beep", "press me").
> `describe()` acts like a non-virtual function: `check()` only knows `const Device<Derived>&`, so it
> calls `Device<Derived>::describe()`. The work of `virtual` is done by `self_test()` in
> `Device<Derived>`: `static_cast<const Derived*>(this)->run_self_test()`. `Derived` is `Buzzer` or
> `Button`, so the cast knows the real class, and it is decided when the program is built, not at run
> time.

**Session 8 had one `check(const Device&)`. How many `check()` functions does the
compiler make here? What are their parameters?**

> _Answer:_
> Two: `check<Buzzer>(const Device<Buzzer>&)` and `check<Button>(const Device<Button>&)`. One for each
> `Derived` that `check()` is called with. Session 8 had only one `check(const Device&)` for all devices.

**Session 8 could keep a `Buzzer` and a `Button` in one array of `const Device*`. Can
this version? Why?**

> _Answer:_
> No. `Device` alone is not a type, it is a template. `Device<Buzzer>` and `Device<Button>` are two
> different classes, with no common base class. So there is no pointer type that can point to both,
> and no `std::array<const Device*, 2>`. To keep them in one array, they would need a common base
> class with `virtual` functions again, like in Session 8.

**Which `Buzzer` is smaller? By how much? What is gone?**

> _Answer:_
> The class template `Buzzer` is smaller: 24 bytes against 28 bytes, 4 bytes less.
> Gone is the vptr, the hidden pointer to the vtable that every object of a class with `virtual`
> functions has (4 bytes on the RP2040). The 24 bytes left are `name_`, the `std::string`. The vtables
> of `Device`, `Buzzer` and `Button` in Flash are gone too.

**Give one thing the `virtual` version does better, and one thing the class template
version does better.**

> _Answer:_
> `virtual` does better: one `Device*` array or `Device&` can hold any mix of devices, chosen while the
> program runs, and there is only one `check()` function in Flash.
> The class template does better: no vptr in each object and no vtable, so less RAM and Flash, and the
> calls are direct and can be inlined. A missing `run_self_test()` is a compile error.

**Attached file(s):**

> _Filename:_ `code/devices_static.cpp`, `../exercise8/code/devices.cpp` (the `sizeof` line, step 6)

---

*Read more (optional): Beginning C++17, Chapter 16 ("Understanding Class Templates",
"Defining Class Templates", "Instantiating a Class Template"). Real-Time C++, Sect. 4.5
("The Real Overhead of Dynamic Polymorphism"), pp. 70-71, and Sect. 5.7 ("Static
Polymorphism"), pp. 97-99.*
