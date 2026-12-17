# Exercise Session 11

Work through the exercises in order. Write answers in the `_Answer:_` blocks. Commit this
file and your `.cpp` and `.h` files.

Exercises 1-3 are for the session. Exercises 4 and 5 are homework.
See [`homework.md`](homework.md).

---

## Exercise 1: Tasks in a round-robin

**Goal:** Turn a climate monitor with everything in one loop into a list of tasks that
`execute()` runs in turn, with a fixed step.

### Instructions

1. Create a project `tasks`. Copy the files inside [`code/sensor/`](code/sensor/) and
   [`code/tasks/`](code/tasks/) into the project folder, next to `CMakeLists.txt`. Copy
   the files, not the two folders: the project has no subfolders. `tasks.cpp` replaces
   the generated one.
2. In `CMakeLists.txt`, add `i2c_bus.cpp` and `shtc3.cpp` to
   `add_executable(tasks ...)`. Add `hardware_i2c` to `target_link_libraries`.
3. Read `tasks.cpp`. `measure()`, `check()` and `report()` are the tasks. Each one takes
   a `Climate&`. `heartbeat()` is a fourth task that nothing calls yet. Open the Serial
   Monitor, build and run.
4. Fill in TODO 1. A pointer to a function like `measure()` has the type
   `void (*)(Climate&)`. `using Task = ...;` gives a type a second name.
5. Fill in TODO 2. The parameters are `const std::array<Task, TASK_COUNT>& tasks` and
   `Climate& climate`. A `Task` is called like a function: `task(climate)`.
6. Fill in TODO 3. The name of a function without brackets is a pointer to it:
   `{measure, check, report}`. Build and run. The output is the same as in step 3.
7. Add `heartbeat` to the array and make `TASK_COUNT` 4. Build and run. Count how many
   times the LED changes in 10 seconds.
8. In `report()`, add `sleep_ms(SLOW_MS);` as the first line. Build and run. Count the
   LED changes in 10 seconds again. Remove the line.

| | Step 7 | Step 8 |
|---|---|---|
| LED changes in 10 seconds | ⏳ on the board (expect ≈ 19) | ⏳ on the board (expect ≈ 4) |

### Checklist

- [x] TODO 1-3 filled in; `heartbeat` is in the array
- [x] `main()` has no loop: it ends with `execute(tasks, climate);`
- [ ] The LED blinks; table filled in; the `sleep_ms(SLOW_MS)` line is removed

**Compare `main()` in step 3 and in step 6. What did you change in `main()` and in
`execute()` to add `heartbeat` in step 7?**

> _Answer:_
> In step 3, `main()` ends with a `while (true)` loop that calls `measure(climate)`, `check(climate)`,
> `report(climate)` and `sleep_ms(STEP_MS)` itself. In step 6, `main()` has no loop: it puts the
> functions in `const std::array<Task, TASK_COUNT> tasks {measure, check, report}` and ends with
> `execute(tasks, climate);`. The loop moved into `execute()`, which calls every pointer in the array
> with `task(climate)` and then waits `STEP_MS`.
> To add `heartbeat` in step 7 I only added `heartbeat` to the array and made `TASK_COUNT` 4.
> `execute()` did not change at all: it does not know which tasks there are, it runs whatever is in
> the array.

**`heartbeat()` does not use the `Climate`. Why does it still take a `Climate&`?**

> _Answer:_
> All the tasks sit in one array, and an array holds one type: `Task`, which is
> `void (*)(Climate&)`. A function pointer can only point to a function with exactly that signature,
> and `execute()` calls every task the same way, `task(climate)`. So `heartbeat()` must take a
> `Climate&` too, even if it does not use it. Its parameter has no name, so the compiler gives no
> "unused parameter" warning.

**What happened to the LED in step 8, and why? What must every task do, so that the
others run on time?**

> _Answer:_
> Step 7: the LED changes about every half second (one round = `STEP_MS` 500 ms + about 13 ms for
> the measurement + printing, so about 19 changes in 10 s). Step 8: only about 4 changes in 10 s, one
> every ~2.5 s. `report()` now sleeps 2000 ms, and `heartbeat()` only runs after `report()` has
> returned. The tasks run one after the other on one core, and a task can't be interrupted by the next
> one (cooperative round-robin). So one slow task delays all the others.
> Every task must do a short piece of work and return quickly: no `sleep_ms()`, no waiting loops. The
> only waiting is the one `sleep_ms(STEP_MS)` in `execute()`.

**Attached file(s):**

> _Filename:_ `code/tasks/tasks.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 18 ("Pointers to Functions", "Defining
Pointers to Functions", "Callback Functions for Higher-Order Functions", "Type Aliases
for Function Pointers"). Real-Time C++, Sect. 11.1 ("Multitasking Schedulers"),
pp. 219-221, and Sect. 11.2 ("Task Timing"), pp. 221-222.*

---

## Exercise 2: Functions on the other core

**Goal:** Let Core 1 run functions for Core 0 through the FIFOs, given as a callback, a
lambda and a function object, and ask for the result blocking and non-blocking.

### Instructions

1. Create a project `rpc`. Copy the files inside [`code/rpc/`](code/rpc/) into the
   project folder. `rpc.cpp` replaces the generated one.
2. In `CMakeLists.txt`, add `core_rpc.cpp` to `add_executable(rpc ...)`. Add
   `pico_multicore` to `target_link_libraries`.
3. Read `core_rpc.h` and `core_rpc.cpp`. The header says what there is, the `.cpp` shows
   how it works. Core 0 sends a command: the number of a function and one argument. Core 1
   runs the function and sends the result back. A command is one 32-bit value. So is a
   result. An `rpc::Function` is a `std::function`: it holds anything that can be called
   with one `std::uint32_t` and returns one.
4. Read `rpc.cpp`. `which_core()` and `slow_double()` are finished callbacks: plain
   functions, added with `rpc::add(SLOW_DOUBLE, slow_double);`. Open the Serial Monitor,
   build and run. Two lines say `no function`.
5. Fill in TODO 1, the lambda. It starts with `[limit](std::uint32_t value)`. `[limit]`
   gives the lambda its own copy of `limit`. `std::min(a, b)` returns the smaller one.
6. Fill in TODO 2, the function object. The line is
   `std::uint32_t operator()(std::uint32_t value)`. An object of a class with
   `operator()` is called like a function. `Total {}` makes one.
7. Fill in TODO 3. `rpc::send(id, argument)` returns at once. `rpc::ready()` is `false`
   until the result is there. `rpc::receive()` returns the result.
8. Build and run. Watch `clamp` and `total` for a few rounds. Watch the LED.

| | Blocking (`rpc::call`) | Non-blocking (`rpc::send`, `rpc::ready`) |
|---|---|---|
| The LED while Core 1 works | Stands still for 1 s | Blinks fast, a toggle every 50 ms |
| LED toggles while waiting | - | ⏳ on the board (expect ≈ 20) |

### Checklist

- [x] TODO 1-3 filled in
- [ ] No line says `no function`; `which_core(0) = 1`
- [ ] Table filled in

**Which core ran `which_core()`? `rpc::add()` took a function pointer, a lambda and a
function object. Why does one parameter type fit all three?**

> _Answer:_
> Core 1: the output says `which_core(0) = 1`, while `main()` runs on core 0. The function is called
> inside `serve()`, which runs on Core 1.
> `rpc::add()` takes an `rpc::Function`, which is `std::function<std::uint32_t(std::uint32_t)>`. A
> `std::function` is not tied to one kind of callable: it holds anything that can be called with one
> `std::uint32_t` and returns one (type erasure). The function pointer `which_core`, the closure of
> the lambda `[limit](std::uint32_t value) {...}` and the object `Total {}` all fit that signature, so
> all three convert to the same type, and `serve()` calls them all the same way:
> `functions[id](argument)`. The `Total` object even keeps its state inside the `std::function`:
> `total` gives 1, 3, 6, 10, 15, ...

**What did the LED do while Core 1 worked, blocking and non-blocking? What can Core 0
do in each case? When is blocking good enough?**

> _Answer:_
> Blocking (`rpc::call`): the LED stands still for the whole second. Core 0 is stuck in
> `multicore_fifo_pop_blocking()` inside `receive()` and can do nothing else.
> Non-blocking (`rpc::send`, `rpc::ready`): the LED blinks fast, about 20 toggles (1000 ms / 50 ms).
> Core 0 keeps working and only asks `ready()` between its own jobs. It could also read buttons, update
> a screen, and so on.
> Blocking is good enough when the call is short (`which_core`, `clamp` and `total` take
> microseconds), or when Core 0 has nothing else to do and needs the result before it can go on. Then
> it is the simpler code.

**A student moves the lambda into a function. `main()` calls `add_clamp()` and then
`rpc::start()`. What goes wrong when Core 1 runs the lambda? Why is `[limit]` right?**

```cpp
void add_clamp()
{
    std::uint32_t limit {CLAMP_LIMIT};
    rpc::add(CLAMP, [&limit](std::uint32_t value) { return std::min(value, limit); });
}
```

> _Answer:_
> `limit` is a local variable of `add_clamp()`. `[&limit]` puts only a reference (the address of
> `limit`) into the closure. The closure is kept in the global `functions` array, but `limit` dies when
> `add_clamp()` returns, before `rpc::start()`. When Core 1 runs the lambda later, the reference
> dangles: it reads a place on the stack that other calls have overwritten since (undefined
> behaviour). `clamp` gives random results, or worse. It compiles without an error, so nothing warns
> you.
> `[limit]` copies the value 5 into the closure itself, and the closure lives inside the
> `std::function` in `functions` for as long as the program runs. So the lambda always has its own,
> valid 5. Also, Core 1 then never reads a variable that Core 0 could change at the same time.

**Attached file(s):**

> _Filename:_ `code/rpc/rpc.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 18 ("Function Objects", "Basic Function
Objects", "Lambda Expressions", "Defining a Lambda Expression", "The Capture Clause",
"Capturing by Value", "Capturing by Reference", "The std::function<> Template").
Real-Time C++, Sect. 6.18 ("Use Lambda Expressions"), pp. 139-140, and Sect. A.9
("Lambda Expressions"), pp. 379-380.*

---

## Exercise 3: A GUI on two cores

**Goal:** Split the GUI from Session 9 over the two cores: Core 0 has the knob and the
OLED, Core 1 measures, and they talk through the FIFOs.

### Instructions

1. Create a project `dual_gui`. Copy the files inside [`code/sensor/`](code/sensor/),
   [`code/oled/`](code/oled/), [`code/gui/`](code/gui/) and
   [`code/dual_gui/`](code/dual_gui/) into the project folder. `dual_gui.cpp` replaces
   the generated one.
2. In `CMakeLists.txt`, add `i2c_bus.cpp`, `shtc3.cpp`, `ssd1306.cpp`, `shape.cpp`,
   `text.cpp` and `progress_bar.cpp` to `add_executable(dual_gui ...)`. Add
   `hardware_i2c`, `hardware_adc` and `pico_multicore` to `target_link_libraries`.
3. Read `dual_gui.cpp`. `main()` runs on Core 0: the knob and the OLED.
   `measure_on_core1()` is for Core 1: the sensor. Build and run. Turn the knob.
4. Find how the period gets from Core 0 to Core 1. `multicore_fifo_wready()` is `true`
   if the FIFO has room. `multicore_fifo_push_blocking(value)` puts a value in.
   `multicore_fifo_rvalid()` is `true` if a value waits. `multicore_fifo_pop_blocking()`
   takes it out.
5. Fill in TODO 1: `multicore_launch_core1(function)`.
6. Fill in TODO 2. `to_tenths()` turns a `float` into tenths. `pack()` puts two values
   into one.
7. Fill in TODO 3. Use `temperature_of()`, `humidity_of()` and `tenths_text()`. The label
   has `set_text()`, the bar has `set_percent()`.
8. Build and run. Breathe on the sensor. It is the part marked "TEMP & HUM" on the
   PicoBricks.
9. Turn the knob to the right end: the OLED shows `every 2200 ms`. Breathe on the sensor
   and turn the knob back and forth. The OLED has three lines of text: the temperature,
   the humidity and `every ... ms`. Watch which of them change right away, and which
   change only after a delay.

| | Core 0 | Core 1 |
|---|---|---|
| Parts it uses: knob, OLED, sensor | Knob (GP26, ADC 0), OLED | Sensor (SHTC3) |
| What it sends to the other core | The new period in ms, when the knob changes | One measurement: temperature and humidity in tenths, 16 bits each, in one 32-bit value |

### Checklist

- [x] TODO 1-3 filled in
- [ ] The OLED shows the temperature and the humidity, and they follow your breath
- [ ] Table filled in

**In step 9, which of the three lines on the OLED changed right away, and which changed
only after a delay? Why? Compare with step 8 of Exercise 1, where one slow task was enough to slow down the LED.**

> _Answer:_
> Right away: `every ... ms`. Core 0 reads the knob about every 0.2 s (`UPDATE_MS` 100 ms + 6 ms of
> knob samples + about 90 ms to send the 1 KB picture at 100 kHz) and writes that line itself, without
> waiting for Core 1.
> After a delay: the temperature and the humidity, up to 2.2 s at the right end. Core 1 measures once
> per period and sleeps `period_ms` in between, so a new measurement comes at most every 2.2 s. A new
> period also only counts once Core 1 wakes up and empties the FIFO. (If you turn the knob back and
> forth a lot during one sleep, the 8 FIFO slots fill up, `multicore_fifo_wready()` is false, and the
> `every` line also waits until Core 1 empties the FIFO.)
> But the knob and the screen never froze: the slow part (measuring and sleeping) runs on the other
> core, so it can't hold up Core 0. In Exercise 1, step 8, all tasks shared one core, so one slow task
> (`report()` with `sleep_ms(2000)`) held up the LED too.

**A measurement is two numbers, but a FIFO slot is one 32-bit value. How do both get
through? What would not work with two `float`s?**

> _Answer:_
> `to_tenths()` first turns each `float` into a whole number of tenths (21.5 C → 215,
> 45.3 % → 453). Then `pack()` puts the temperature into the top 16 bits and the humidity into the low
> 16 bits: `(temperature << 16) | (humidity & 0xFFFF)`. Core 0 takes them apart with
> `temperature_of()` (`>> 16`) and `humidity_of()` (`& 0xFFFF`), and `tenths_text()` puts the dot
> back. 16 bits hold up to 65535 tenths, more than enough.
> Two `float`s are 2 × 32 = 64 bits: they don't fit in one slot. Sent as two pushes, the pair can
> break: Core 1 skips when the FIFO is full, so it could push the temperature and then find no room
> for the humidity. Both are just 32-bit values, so Core 0 can't tell which is which, and the
> temperature and the humidity get mixed up or come from different measurements. One slot = one whole
> measurement.

**The I2C bus is the one thing both cores share: the OLED and the sensor are on it. Read
`write()` in `i2c_bus.cpp`. What do the two `mutex` lines do? What could happen without
them?**

> _Answer:_
> `mutex_enter_blocking(&mutex_)` locks the bus before the transfer. If the other core holds the
> mutex, this core waits there until it is free. `mutex_exit(&mutex_)` unlocks it after the transfer,
> so the waiting core can go on. So only one core at a time uses the I2C controller `i2c0` and its two
> wires. The code between them is a critical section, kept short (one transfer).
> Without them, Core 0 (sending the 1 KB picture to the OLED) and Core 1 (talking to the SHTC3) could
> use the same `i2c0` registers at the same time: a race condition. The bytes for the OLED and the
> sensor would get mixed on the bus: wrong addresses, garbage pixels, `measure failed` or wrong values
> from the sensor, or a stuck bus (a device holding SDA low).

**Attached file(s):**

> _Filename:_ `code/dual_gui/dual_gui.cpp`, `code/CMakeLists.txt`

*Read more (optional): Real-Time C++, Sect. 3.8 ("Generalized Constant Expressions with
constexpr"), pp. 46-47, and Sect. 11.7 ("Preemptive Multitasking"), pp. 228-229.
Programming Embedded Systems, Sect. 8.3.1 ("Shared Data and Race Conditions").*

Exercises 4 and 5 continue in [`homework.md`](homework.md).
