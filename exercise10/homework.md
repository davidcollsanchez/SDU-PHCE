# Exercise Session 10, Homework

Do these after Exercises 1-3, in [`instructions.md`](instructions.md). Write answers in the
`_Answer:_` blocks. Commit this file and your `.cpp` and `.h` files.

You need no PicoBricks. The Serial Monitor shows the output.

---

## Exercise 4: An error for bad data

**Goal:** Add a new error to `Error` for a value that the sensor can't measure, and
handle it with `Result`.

### Instructions

1. Create a project `checked`. Copy [`code/checked.cpp`](code/checked.cpp) into the
   project folder: it replaces the generated one. Copy `result.h` from your `errors`
   project to the same place.
2. Open the Serial Monitor, build and run. Fill in the "Before" column.
3. In `result.h`, add `OutOfRange` to `Error`. Give it the text `"out of range"` in
   `to_string()`.
4. Fill in TODO 1 and TODO 2 in `checked.cpp`.
5. Build and run. Fill in the "After" column.

| Raw value | Before (step 2) | After (step 5) |
|---|---|---|
| `0x6666` | 24.9989 C | 24.9989 C |
| `0x0000` | -45 C | error, out of range |
| `0x6800` | 26.0938 C | 26.0938 C |
| `0xFFFF` | 129.997 C | error, out of range |
| `0x6A00` | 27.4609 C | 27.4609 C |

### Checklist

- [x] `OutOfRange` added to `Error` and to `to_string()`
- [x] TODO 1-2 filled in; table filled in

**Which lines were wrong in step 2? Could someone who only reads the output tell?**

> _Answer:_
> Lines 2 and 4: `0x0000` gave -45 C (a bus stuck low) and `0xFFFF` gave 129.997 C (a bus with nothing
> on it). Neither is a measurement.
> Someone who only reads the output can't tell: they look like normal temperatures, just very cold or
> very hot. Only someone who knows that the SHTC3 measures from -40 to 125 C could guess.

**`to_celsius()` could return a special number for bad data, like -1000. Why is an
`Error` better?**

> _Answer:_
> -1000 is still a `float`. Nothing forces the caller to check it, so it can end up in an average or on
> the screen as a temperature. Every function needs its own magic number, which must be documented and
> must never be a real value. And -1000 can't say why it failed.
> With `Result<float, Error>` the return type shows that it can fail, the value is only used after
> `ok()`, and the error says what went wrong (`NoAnswer`, `OutOfRange`), with a text from
> `to_string()`.

**`Error` got a third value. Which parts of the code did you have to change? Which parts
stayed the same? Did `Result` change?**

> _Answer:_
> Changed: `enum class Error` (the new value `OutOfRange`), `to_string()` (a new `case`),
> `to_celsius()` (the range check that returns the error) and `main()` (print the value only if
> `ok()`, else the error).
> Stayed the same: the class template `Result`. It works for any error type `E`, so a new value in
> `Error` needs no change in it. `errors.cpp` also builds and works unchanged with the new `result.h`.
> The `switch` in `to_string()` has no `default`, so with `-Wall` the compiler warns if a value of
> `Error` is missing there.

**A real monitor gets `NoAnswer` once, and then `OutOfRange` ten times in a row. What
could it do for each?**

> _Answer:_
> `NoAnswer` once: a short glitch on the bus. Log a warning, keep showing the last good value and try
> again at the next measurement.
> `OutOfRange` ten times in a row: not a glitch, the sensor or its wires are broken (0x0000 = line held
> low, 0xFFFF = nobody there). Count the errors in a row. After a limit: log an error, stop showing a
> temperature (show "--" or raise an alarm), and try to recover: free the bus and start the sensor
> again. If even that does not help, a reset (the watchdog) is the last step.

**Attached file(s):**

> _Filename:_ `code/checked.cpp`, `code/errors/result.h` (one `result.h` for `errors` and `checked`),
> `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 15 ("Handling Errors"), and Chapter 16
("Understanding Class Templates", "Instantiating a Class Template").*

---

## Exercise 5: Guards at compile time

**Goal:** Stop the build with `static_assert` when the ADC settings can't work.

### Instructions

1. Create a project `adc_guard`. Copy [`code/adc_guard.cpp`](code/adc_guard.cpp) into the
   project folder: it replaces the generated one. In `CMakeLists.txt`, add `hardware_adc`
   to `target_link_libraries`.
2. Open the Serial Monitor, build and run. The program reads pin 26. On a PicoBricks
   that is the pot. Without one, the numbers have no meaning: that is fine.
3. Set `ADC_BITS` to 16. Build and run. Read the output. Put 12 back.
4. Fill in TODO 1. `static_assert(condition, "message");` checks the condition during the
   build. If it is false, the build stops and shows the message.
5. Set `ADC_BITS` to 16 again. Build and read the error. Put 12 back.
6. Fill in TODO 2. `std::numeric_limits<Sample>::max()` is the biggest value a `Sample`
   can hold. `using Sample = std::uint16_t;` gives the type a second name.
7. Change `Sample` to `std::uint8_t`. Build and read the error. Then also set `ADC_BITS`
   to 8 and build again. Put `std::uint16_t` and 12 back.
8. Fill in TODO 3. In `main()`, change `AdcInput<POT_PIN>` to `AdcInput<15>`. Build and
   read the error. Put `POT_PIN` back.

| Change | Does it build? | The message |
|---|---|---|
| `ADC_BITS` is 16, no guard (step 3) | Yes, only a warning: `right shift count >= width of type` | - |
| `ADC_BITS` is 16 (step 5) | No | `static assertion failed: ADC_BITS must be from MIN_BITS to HARDWARE_BITS` (`the comparison reduces to '(16 <= 12)'`) |
| `Sample` is `std::uint8_t`, `ADC_BITS` is 12 (step 7) | No | `static assertion failed: a Sample can't hold ADC_MAX` (`the comparison reduces to '(4095 <= 255)'`) |
| `Sample` is `std::uint8_t`, `ADC_BITS` is 8 (step 7) | Yes | - |
| `AdcInput<15>` (step 8) | No | `static assertion failed: Pin must be an ADC pin, from FIRST_ADC_PIN to LAST_ADC_PIN` (`the comparison reduces to '(15 >= 26)'`) |

### Checklist

- [x] TODO 1-3 filled in; table filled in
- [x] `ADC_BITS` is 12, `Sample` is `std::uint16_t` and the pin is `POT_PIN` again

**What did the program print in step 3? When would you have found that mistake without
the guard, and when do you find it with the guard?**

> _Answer:_
> `ADC_BITS 16, ADC_MAX 65535`, then `0 = 0 V` every second, whatever the knob. `read()` shifts right by
> `HARDWARE_BITS - ADC_BITS` = 12 - 16. The two are unsigned, so that is 4294967292: a shift by 32 bits
> or more is undefined behaviour, and on the Pico it gave 0. The compiler only warned. Even a working
> reading would have been turned into volts with the wrong `ADC_MAX`.
> Without the guard I find the mistake only when the program runs on the board and someone looks at the
> numbers (or never, if they just look a bit off). With the guard I find it while building, before
> anything is flashed, with a message that says what is wrong.

**What does a `static_assert` that holds cost in flash and in time? Compare it with an
`if` that checks the same thing when the program runs.**

> _Answer:_
> Nothing: 0 bytes of flash and 0 time. The compiler checks it during the build and makes no code for
> it.
> An `if` checks while the program runs: it takes flash, it takes time every time it runs (in `read()`:
> on every reading), and it can only react on the board (print an error, stop). For a condition that
> only uses constants, the build is the better place: then a wrong program never gets onto the Pico.

**Why did `std::uint8_t` build with 8 bits but not with 12? Why is comparing with
`ADC_MAX` better than checking `sizeof(Sample) >= 2`?**

> _Answer:_
> `std::numeric_limits<std::uint8_t>::max()` is 255. With 8 bits, `ADC_MAX` is 2^8 - 1 = 255: it fits.
> With 12 bits, `ADC_MAX` is 4095 > 255: it does not fit, the top bits of a reading would be lost.
> `ADC_MAX` is the biggest value that is really stored, so comparing with it checks exactly what matters
> and follows `ADC_BITS` by itself. `sizeof(Sample) >= 2` only counts bytes: it would reject
> `std::uint8_t` with 8 bits, which is fine, and it would accept a 2-byte type that is too small, like
> `std::int16_t` (max 32767) with 16 bits (`ADC_MAX` 65535).

**Can `static_assert` check the value that `pot.read()` returns? Why? Why is the pin a
template argument here, and not a constructor argument?**

> _Answer:_
> No. `pot.read()` depends on the knob, so its value is only known when the program runs.
> `static_assert` needs a value the compiler knows during the build (a constant expression).
> The pin is a template argument because then it is a constant the compiler knows: `static_assert` in
> the class can check it, and a wrong pin stops the build. A constructor argument is a normal value
> known only at run time; it could only be checked with an `if` on the board. Each pin also gives its
> own type (`AdcInput<26>`), and `Pin - FIRST_ADC_PIN` is worked out by the compiler.

**Attached file(s):**

> _Filename:_ `code/adc_guard.cpp`, `code/CMakeLists.txt`

---

*Read more (optional): Beginning C++17, Chapter 2 ("Finding the Limits"), Chapter 3
("Aliases for Data Types"), Chapter 10 ("Static Assertions"), and Chapter 16 ("Nontype
Class Template Parameters", "Using static_assert() in a Class Template"). Real-Time C++, Sect. 3.9 ("static
assert"), p. 47, Sect. 3.10 ("Using `<limits>`"), pp. 47-48, and Sect. A.4
("Compile-Time Assert"), p. 367.*
