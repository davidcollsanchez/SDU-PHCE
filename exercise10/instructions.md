# Exercise Session 10

Work through the exercises in order. Write answers in the `_Answer:_` blocks. Commit this
file and your `.cpp` and `.h` files.

Exercises 1-3 are for the session. Exercises 4 and 5 are homework.
See [`homework.md`](homework.md).

---

## Exercise 1: Logging with levels

**Goal:** Log a climate monitor at four levels, once with C macros and once with a C++
function template, and switch levels off at compile time.

### Instructions

1. Create a project `logging`. Copy the files inside [`code/sensor/`](code/sensor/) and
   [`code/logging/`](code/logging/) into the project folder, next to `CMakeLists.txt`.
   Copy the files, not the two folders: the project has no subfolders. `logging.cpp`
   replaces the generated one.
2. In `CMakeLists.txt`, add `i2c_bus.cpp` and `shtc3.cpp` to
   `add_executable(logging ...)`. Add `hardware_i2c` to `target_link_libraries`.
3. Read `c_log.h`. In a macro, `...` takes any number of arguments and `__VA_ARGS__` puts
   them back. Fill in TODO 1.
4. Read `log.h`. A call looks like `logging::log<Severity::Info>("%.1f C", temperature)`:
   the level goes between `<` and `>`.
5. Fill in TODO 2 with `if constexpr (condition)`. It is an `if` that the compiler
   decides. If the condition is false, the code inside is left out of the program. Compare
   two levels with `>=`.
6. Fill in TODO 3 in `logging.cpp`.
7. Open the Serial Monitor, build and run. Breathe on the sensor until a warning shows,
   then an error. The sensor is the part marked "TEMP & HUM" on the PicoBricks.
8. Set the logging level to warning. In `c_log.h`, set `C_LOG_LEVEL` to
   `C_LOG_LEVEL_WARNING`. In `log.h`, set `ACTIVE_LEVEL` to `Severity::Warning`. Build
   and run. Breathe on the sensor again.
9. Keep both levels at warning. Below the two "measuring" lines, add
   `C_LOG_DEBUG("%d", smaple);`. The typo is on purpose. Build. Then change the line to
   `logging::log<Severity::Debug>("%d", smaple);`. Build and read the error. Remove the
   line.
### Checklist

- [x] TODO 1-3 filled in
- [ ] A warning and an error seen, both ways
- [ ] With both levels at warning, no `DEBUG` or `INFO` line shows
- [x] The typo tried both ways and removed

**Which lines were gone in step 8? For each way: what takes a message that is switched
off out of the program?**

> _Answer:_
> Gone: both `measuring` lines (`[C   DEBUG]` and `[C++ DEBUG]`) and both lines with the temperature and
> the humidity (`[C   INFO ]` and `[C++ INFO ]`). Still there: `sample N`, the `WARN ` lines "getting
> wet", the `ERROR` lines "too wet" and "measure failed".
> C way: the preprocessor. `C_LOG_LEVEL` is `C_LOG_LEVEL_WARNING` (2), so `#if C_LOG_LEVEL <=
> C_LOG_LEVEL_DEBUG` is false and `C_LOG_DEBUG(...)` is defined as nothing. Every `C_LOG_DEBUG(...)` line
> becomes empty text before the compiler even sees it. The same for `C_LOG_INFO`.
> C++ way: the compiler. In `log<Severity::Debug>` and `log<Severity::Info>`, `if constexpr (Level >=
> ACTIVE_LEVEL)` is false, so the compiler throws the body away and the two functions are empty. The
> program only has printing code for `log<Severity::Warning>` and `log<Severity::Error>`.

**In `logging::log<Severity::Info>(...)` the level is a template argument. Why can't it
be a normal argument, like `logging::log(Severity::Info, ...)`?**

> _Answer:_
> `if constexpr` needs a condition that the compiler knows during the build. A template argument is
> known during the build: every level makes its own function (`log<Severity::Debug>`,
> `log<Severity::Warning>`, ...), and in each one `Level >= ACTIVE_LEVEL` is already true or false, so
> the compiler can keep or remove the code.
> A normal argument is only known when the program runs. `if constexpr (level >= ACTIVE_LEVEL)` does not
> build (`'level' is not a constant expression`). With a normal `if`, the printing code would always be
> in the program and the check would run on every call, also for messages that are switched off.

**Step 9: which line built with the typo, and which did not? Why? Which one do you want
in a real project?**

> _Answer:_
> `C_LOG_DEBUG("%d", smaple);` built. With the level at warning the macro is empty, so the preprocessor
> deletes the whole line and the compiler never sees `smaple`. The bug hides until someone switches
> debug back on; then it fails with `'smaple' was not declared in this scope; did you mean 'sample'?`.
> `logging::log<Severity::Debug>("%d", smaple);` did not build: `error: 'smaple' was not declared in this
> scope; did you mean 'sample'?`. The call is normal C++, so the compiler checks the names and types of
> the arguments even when the message is switched off. `if constexpr` only drops the code inside
> `log()`.
> In a real project I want the C++ way: mistakes show at once, at every level, and a switched-off
> message still costs nothing.

**Attached file(s):**

> _Filename:_ `code/logging/c_log.h`, `code/logging/log.h`, `code/logging/logging.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 10 ("Defining Preprocessor Macros",
"Defining Function-Like Macros", "Logical Preprocessing Directives"), Chapter 9
("Nontype Template Parameters"), and Chapter 8 ("String Views: The New
Reference-to-const-string"). Real-Time C++, Sect. 3.8 ("Generalized Constant
Expressions with constexpr"), pp. 46-47, and Sect. 5.9 ("Variadic Templates"),
pp. 102-104.*

---

## Exercise 2: Exceptions or `Result`

**Goal:** Handle a sensor that does not answer in two ways, with a `Result` return value
and with an exception, and measure what each one costs.

### Instructions

1. Create a project `errors`. Copy the files inside [`code/sensor/`](code/sensor/) and
   [`code/errors/`](code/errors/) into the project folder, next to `CMakeLists.txt`.
   `errors.cpp` replaces the generated one.
2. In `CMakeLists.txt`, add `i2c_bus.cpp` and `shtc3.cpp` to
   `add_executable(errors ...)`. Add `hardware_i2c` to `target_link_libraries`.
3. Read `result.h`. A function that returns `hw::Result<float, hw::Error>` can end with
   `return 21.5f;` or with `return hw::Error::NoAnswer;`.
4. Read `main()` in `errors.cpp`. There are two sensors. `inside` is the SHTC3 on the
   PicoBricks. `outside` sits on a bus with nothing connected, so it never answers.
5. Fill in TODO 1. Use `bus.is_free()` and `sensor.measure()`.
6. Open the Serial Monitor, build and run. Then, in a terminal inside VS Code, run
   `arm-none-eabi-size build/errors.elf`, like in Session 2. Fill in the first column.
7. Switch exceptions on. The Pico SDK builds without them. In `CMakeLists.txt`, add this
   line above `pico_sdk_init()`:

   ```cmake
   set(PICO_CXX_ENABLE_EXCEPTIONS 1)
   ```

   The code between `#ifdef __cpp_exceptions` and `#endif` in `errors.cpp` is now part
   of the program.
8. Read the class `SensorError` in `errors.cpp`. An exception is an object: this one
   carries the `Error`. Fill in TODO 2. It is thrown like this:
   `throw SensorError {hw::Error::NoAnswer};`.
9. Read `print_or_catch()` below it. `try` holds the code that can throw. The code in
   `catch (const SensorError& error)` runs only if a `SensorError` was thrown.
10. Build and run. Run `arm-none-eabi-size build/errors.elf` again. Fill in the second
    column.

| | Exceptions off (step 6) | Exceptions on (step 10) |
|---|---|---|
| `text` (bytes) | 24096 | 40132 |
| 1000 failed reads with `Result` (us) | ⏳ on the board | ⏳ on the board |
| 1000 failed reads with exceptions (us) | - | ⏳ on the board |

### Checklist

- [x] TODO 1-2 filled in
- [ ] `outside` prints `error, no answer` and `caught, no answer`
- [ ] Table filled in

**How many bytes did the exceptions add to `text`? How much longer does one failed read
take with an exception than with `Result`?**

> _Answer:_
> 40132 - 24096 = 16036 bytes, about 16 KB: `text` grew by two thirds. That is the unwinder (the code
> that walks back up the stack to the right `catch`), the unwind tables that tell it how to leave every
> function, the code that makes and frees the exception object, and the type information that `catch`
> compares.
> One failed read: (exceptions time - `Result` time) / 1000. ⏳ on the board. The `Result` way costs one
> I2C address byte that nobody answers (about 100 us at 100 kHz). The exception way costs the same, plus
> making the exception object, searching the tables and unwinding the stack: expect it to be clearly
> slower per failed read.

**Look at the first line of `read_temperature()` and of `read_temperature_or_throw()`.
Which one shows that it can fail? What must the caller do in each case?**

> _Answer:_
> `hw::Result<float, hw::Error> read_temperature(...)` shows it: the return type says "a `float` or an
> `Error`". The caller must check `ok()` first, use `value()` only if it is `true`, and else handle
> `error()`. If it forgets, it uses a value that has no meaning (`0.0`).
> `float read_temperature_or_throw(...)` looks like it always gives a `float`. Nothing in the line says
> it can fail. The caller must call it inside a `try` with a `catch (const SensorError&)` (there, or in a
> function further up). If nobody catches it, `std::terminate()` stops the program.

**Give one reason to pick exceptions, and one to pick `Result`, for a program on the
Pico.**

> _Answer:_
> Exceptions: an error can't be ignored by mistake, and it jumps over many layers of functions to the
> one `catch` that can handle it, so the normal code has no `if (!result.ok())` after every call. A
> constructor has no return value, so throwing is its only way to report that it failed.
> `Result`: no 16 KB of extra flash, it works with the SDK default (exceptions off), and a failed read
> costs a few known instructions, so the timing stays predictable. On a sensor, "no answer" is normal,
> not exceptional, and the function's first line shows that it can fail.

**Attached file(s):**

> _Filename:_ `code/errors/errors.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 15 ("Handling Errors", "Understanding
Exceptions", "Throwing an Exception", "The Exception-Handling Process", "Class Objects as
Exceptions", "Deriving Your Own Exception Classes"). Real-Time C++, Sect. 10.7 ("Recognizing and Handling Memory Limitations"),
pp. 215-217.*

---

## Exercise 3: A watchdog

**Goal:** Let the watchdog timer reset the Pico when the program hangs, and follow it in
the log.

### Instructions

1. Create a project `watchdog`. Copy the files inside [`code/sensor/`](code/sensor/) and
   [`code/watchdog/`](code/watchdog/) into the project folder, next to `CMakeLists.txt`.
   `watchdog.cpp` replaces the generated one. Copy your `log.h` from the `logging`
   project to the same place. Set `ACTIVE_LEVEL` in it back to `Severity::Debug`.
2. In `CMakeLists.txt`, add `i2c_bus.cpp` and `shtc3.cpp` to
   `add_executable(watchdog ...)`. Add `hardware_i2c` and `hardware_watchdog` to
   `target_link_libraries`.
3. Read `main()` in `watchdog.cpp`. Find the bug: a loop that never ends while the
   button is down.
4. Open the Serial Monitor, build and run. Press the button. Wait ten seconds. Then
   press Run again to get the program back.
5. Fill in TODO 1. `watchdog_caused_reboot()` returns `true` if the watchdog caused the
   last reset.
6. Fill in TODO 2: `watchdog_enable(WATCHDOG_MS, PAUSE_ON_DEBUG)`. It starts a timer that
   resets the Pico when it runs out.
7. Fill in TODO 3: `watchdog_update()`. It starts the timer again from `WATCHDOG_MS`.
8. Build and run. Press the button. Count the seconds from `stuck` to the next line.
9. Set `UPDATE_MS` to 5000. Build and run. Don't touch the button. Watch for a minute.
   Then put 1000 back.

| | Without the watchdog (step 4) | With the watchdog (step 8) |
|---|---|---|
| The next line after `stuck` | None: the Pico stays stuck until Run is pressed | `[C++ WARN ] the watchdog reset the Pico` |
| Seconds from `stuck` to that line | - | ⏳ on the board (expect about 2) |

### Checklist

- [x] TODO 1-3 filled in
- [ ] After `stuck`, the Pico starts again by itself and logs a warning
- [ ] Table filled in; `UPDATE_MS` is 1000 again

**What did the Pico do after `stuck` in step 4, and in step 8? How long did step 8 take?
Where does that time come from?**

> _Answer:_
> Step 4: nothing more. The CPU spins in the inner `while (true)` forever: no measurements, no output.
> Only pressing Run (a reset by hand) brings the program back.
> Step 8: after about 2 s the Pico reset by itself, logged `[C++ WARN ] the watchdog reset the Pico`
> and went on measuring.
> The time comes from the watchdog timer. `watchdog_enable(3000, ...)` starts it at 3000 ms and every
> `watchdog_update()` starts it again from 3000 ms. The last update was at the end of the loop before;
> then `sleep_ms(1000)` ran, and then the button check went into `stuck`. So about 1 s of the 3 s was
> already used: 3000 - 1000 = about 2 s. The watchdog counts from the last update, not from `stuck`.

**After a reset, how does the program know that the watchdog did it? Why is that worth a
warning?**

> _Answer:_
> `watchdog_caused_reboot()` reads the REASON register of the watchdog. The hardware sets it when the
> watchdog resets the chip, and it survives that reset. A normal start (power on, Run button) clears it.
> It is worth a warning because the program did not end in a normal way: something hung (a bug, a
> stuck bus, a loop that never ends). The reset hides that: afterwards everything looks fine again.
> The warning in the log shows that it happened and how often, which is the clue to find the bug. The
> data in RAM from before the reset is lost too.

**What happened in step 9? Nothing was stuck. What must be true for `UPDATE_MS` and
`WATCHDOG_MS`?**

> _Answer:_
> The Pico reset itself every 3 s, for ever: one measurement, then about 3 s into the 5 s sleep the
> watchdog ran out, the Pico started again with `the watchdog reset the Pico`, one measurement, reset
> again... The program was fine; it only fed the watchdog too seldom.
> The longest time between two `watchdog_update()` calls must be clearly shorter than `WATCHDOG_MS`:
> `UPDATE_MS` plus the rest of the loop (a measurement takes about 13 ms, plus the printing) must stay
> below `WATCHDOG_MS`, with some margin. 1000 ms and 3000 ms is fine; 5000 ms is not. `WATCHDOG_MS`
> can't be very big either: a hang is only found after it (on the RP2040 it can be at most about
> 8.3 s).

**Attached file(s):**

> _Filename:_ `code/watchdog/watchdog.cpp`, `code/watchdog/log.h` (the copy, at `Severity::Debug`),
> `code/CMakeLists.txt`

*Read more (optional): Real-Time C++, Sect. 8.1 ("The Startup Code"), pp. 155-157, and
Sect. 8.7 ("Jump to main() and Never return"), pp. 167-168.*

Exercises 4 and 5 continue in [`homework.md`](homework.md).
