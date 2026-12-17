# Troubleshooting Guide, Exercise Session 11

## Serial Monitor shows nothing

1. Check the Debug Probe wires. You need 3 SWD wires. You also need UART on GP0/GP1.
2. Tick **Console over UART** in the new project. Or check `CMakeLists.txt` for
   `pico_enable_stdio_uart(<name> 1)`.
3. `stdio_init_all();` goes first in `main()`.

## `i2c_bus.h: No such file or directory`, or another `.h` file

The files are in a subfolder like `sensor/` or `gui/`. Move them out, next to
`CMakeLists.txt`. The project has no subfolders.

## `undefined reference to 'hw::...'`, `'gui::...'` or `'rpc::...'`

A `.cpp` file is missing from `add_executable(...)`. Every `.cpp` in the folder goes
there. The `.h` files don't.

## `undefined reference to 'multicore_launch_core1'`, or `pico/multicore.h: No such file`

Add `pico_multicore` to `target_link_libraries` (Exercises 2 and 3).

## `undefined reference to 'i2c_init'` or `'adc_init'`

Add `hardware_i2c` (Exercises 1, 3 and 4) and `hardware_adc` (Exercise 3) to
`target_link_libraries`.

## `I2C bus is stuck` prints, or `measure failed`

A device on the PicoBricks holds an I2C line low. Unplug the USB cables of the Pico and
the PicoBricks, wait a few seconds and plug them in again. A reset or a new flash does
not help.

## `tasks`: `'Task' was not declared in this scope`

TODO 1 is missing, or it is below the place where `Task` is used. The `using` line goes
above `execute()`.

## `tasks`: `too many initializers for 'const std::array<...>'`

The array has more tasks than `TASK_COUNT`. Make `TASK_COUNT` 4 in step 7.

## `tasks`: the LED does not blink

1. `heartbeat` must be in the array.
2. The LED is the red one on the PicoBricks, GP7. Check the Pico sits well on it.

## `rpc`: a line says `no function`

That number has no function yet. Check the `rpc::add(...)` line for it, and that it is
above `rpc::start()`.

## `rpc`: every result is 0, or `which_core(0) = 0`, or the program stops after a few lines

Core 1 did not start. After a flash, the Debug Probe stops Core 1 once more, a moment
after the program starts. `rpc::start()` waits half a second for that. Check that you
did not start Core 1 yourself before it, and press Run again.

## `rpc`: a long error at `rpc::add(TOTAL, Total {})`

`Total` has no `operator()` yet (TODO 2), or it does not take one `std::uint32_t` and
return one.

## `rpc`: `'limit' is not captured`

The lambda uses `limit` but its brackets are empty. Write `[limit]`.

## `rpc`: the program hangs in the first round after TODO 3

`rpc::receive()` waits until a result is there. Call `rpc::send()` first, and only one
`rpc::receive()` for every `rpc::send()`.

## `dual_gui`: the screen says `waiting` and never changes

1. TODO 1 is missing: Core 1 was never started.
2. TODO 2 is missing: Core 1 measures but sends nothing.
3. TODO 3 is missing: Core 0 never looks in the FIFO.
4. The line `multicore_launch_core1(...)` must be below `sleep_ms(PROBE_MS);`. Above it,
   Core 1 is lost after a flash.

## `dual_gui`: the temperature and the humidity are swapped

`pack()` takes the temperature first, then the humidity.

## `dual_gui`: the temperature is ten times too low, like `1.9 C`

Both values go through `to_tenths()` before `pack()`.

## `dual_gui`: the bar shows 100 % all the time

The humidity comes out of the FIFO in tenths. Divide it by `TENTHS` before
`set_percent()`.

## `dual_gui`: the knob stops working after a while

Core 0 called `multicore_fifo_pop_blocking()` without asking `multicore_fifo_rvalid()`
first. With nothing in the FIFO it waits, and the screen waits with it.

## `lambdas`: the colored LED stays dark, or `PICO_DEFAULT_WS2812_PIN` errors

The `target_compile_definitions(lambdas PRIVATE PICO_DEFAULT_WS2812_PIN=6)` line is
missing at the end of `CMakeLists.txt`, or `pico_status_led` is missing in
`target_link_libraries`.

## `lambdas`: `too many initializers` for `callbacks`

`CALLBACK_COUNT` must be the number of entries in the list: 7 after TODO 4.

## `lambdas`: `'display' is not captured`, or `'led' is not captured`

Name it in the brackets, by reference: `[&display]`, `[&led, &rgb, &display]`.

## `lambdas`: the OLED text never shows

The lambda must end with `display.show()`. Drawing only changes the picture in memory.

## `functor`: `no match for call to '(const LedSwitch) (bool)'`

`operator()` is missing, or it is not `const`. A `const LedSwitch` can only call `const`
member functions.

## `functor`: the LED stays dark

The constructor must call `gpio_init(pin_)` and `gpio_set_dir(pin_, GPIO_OUT)`.
