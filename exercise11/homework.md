# Exercise Session 11, Homework

Do these after Exercises 1-3, in [`instructions.md`](instructions.md). Write answers in the
`_Answer:_` blocks. Commit this file and your `.cpp` and `.h` files.

Both exercises need the PicoBricks.

---

## Exercise 4: Lambdas for a button

**Goal:** Read the kinds of lambda in a finished showcase, then write your own lambdas
as the callbacks of a button.

### Instructions

1. Create a project `lambdas`. Copy the files inside [`code/lambdas/`](code/lambdas/) and
   [`code/oled/`](code/oled/) into the project folder. `lambdas.cpp` replaces the
   generated one. Copy `i2c_bus.h` and `i2c_bus.cpp` from [`code/sensor/`](code/sensor/)
   to the same place.
2. In `CMakeLists.txt`, add `click_handler.cpp`, `led.cpp`, `rgb_led.cpp`, `i2c_bus.cpp`
   and `ssd1306.cpp` to `add_executable(lambdas ...)`. Add `hardware_i2c` and
   `pico_status_led` to `target_link_libraries`. Add this line at the end, like in
   Session 5:

   ```cmake
   target_compile_definitions(lambdas PRIVATE PICO_DEFAULT_WS2812_PIN=6)
   ```

3. Open the Serial Monitor, build and run. Read `show_lambda_types()` next to its output.
4. Press the button a few times. Read `main()`: every click runs the next callback in
   `callbacks`.
5. Fill in TODO 1. The display has `clear()`, `draw_text(TEXT_COLUMN, TEXT_PAGE, text)`
   and `show()`.
6. Fill in TODO 2 and TODO 3. The LED has `set(false)`, the colored LED has `off()`.
7. Fill in TODO 4. Build and run. Click through the whole list.
8. Fill in TODO 5. `led.is_on()` tells if the LED is on. Build and run.

### Checklist

- [x] TODO 1-5 filled in
- [ ] The list has seven callbacks; "Combined" does four things; "All off" clears them
- [ ] Your own lambda runs on every click

**Line 4 prints 10, but `value` was already 99 when the lambda ran. Line c) prints 99.
Why?**

> _Answer:_
> `[value]` copies `value` when the lambda is made, not when it is called. `by_value` was made while
> `value` was still 10, so it holds its own 10. `value = AFTER` afterwards changes only the original,
> not the copy. Line c) also captures `[value]` by value, but that lambda is made later, after
> `value = AFTER`, so the copy it takes is 99.

**Line 5 prints `copy = 2, original = 0`. What does `mutable` allow, and what does it
not change?**

> _Answer:_
> A lambda's `operator()` is `const` by default, so it can't change its by-value copies:
> `[original]() { return ++original; }` does not compile. `mutable` makes `operator()` non-const, so
> the lambda may change its own copy, and the change stays in the closure between calls: the first
> call gives 1, the second 2. It does not change the original variable: `original` stays 0, because the
> lambda only ever had a copy.

**In `main()`, the lambdas capture `led`, `rgb` and `display` by reference. Why not by
value? Why are the references still good when the button is pressed, much later?**

> _Answer:_
> By reference, because the lambdas must act on the real hardware objects. A copy of `led` would be a
> second `Led` with its own `on_`, so `is_on()` would be wrong. A copy of `display` would be another
> `Ssd1306` with its own 1 KB `buffer_` inside every lambda: RAM wasted, and each lambda would draw
> into a different buffer. `[&led]` stores only a reference.
> The references stay good because `led`, `rgb` and `display` live in `main()`, and `main()` never
> returns: it ends in `while (true)`. So the objects live at least as long as the callbacks. A
> reference to a local variable of a function that returns would dangle (like `[&limit]` in
> Exercise 2).

**`callbacks` holds `std::function<void()>`. Why can't it hold function pointers,
`void (*)()`? Which of the lambdas in the list would fit in a function pointer?**

> _Answer:_
> A function pointer is only the address of some code: it has no room for data. A lambda with
> captures is an object that carries data (references or copies), so it can't turn into a
> `void (*)()`. Most lambdas in the list capture something: `led_on` (`[&led]`), the colours
> (`[&rgb, red, green, blue]`), `oled_text` (`[&display]`), `combined` (copies of other lambdas) and
> `all_off`. Also, every lambda has its own unnamed type, and an array holds one type.
> `std::function<void()>` is that one type: it holds any callable with no parameters and no return
> value, captures included (type erasure).
> Only `console_print` (`[]`, no captures) would fit in a function pointer.

**Attached file(s):**

> _Filename:_ `code/lambdas/lambdas.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 18 ("Lambda Expressions", "Defining a
Lambda Expression", "Naming a Lambda Closure", "The Capture Clause", "Capturing by
Value", "Capturing by Reference", "Capturing Specific Variables", "The std::function<>
Template"). Real-Time C++, Sect. A.9 ("Lambda Expressions"), pp. 379-380.*

---

## Exercise 5: A function object for an LED

**Goal:** Write a class whose objects are called like a function, and blink the LED with
one.

### Instructions

1. Create a project `functor`. Copy [`code/functor.cpp`](code/functor.cpp) into the
   project folder: it replaces the generated one.
2. Fill in TODO 1. Use a member initializer list for `pin_`. `gpio_init(pin)` and
   `gpio_set_dir(pin, GPIO_OUT)` make a pin an output.
3. Fill in TODO 2. The line is `void operator()(bool on) const`. `gpio_put(pin, on)`
   sets the pin.
4. Fill in TODO 3: `led(true);` switches the LED on. Build and run.
5. In `main()`, below your `LedSwitch`, write the same thing as a lambda. Switch the
   LED off with it: `led_lambda(false);`. Build and run.

   ```cpp
   const auto led_lambda {[pin = LED_PIN](bool on) { gpio_put(pin, on); }};
   ```

### Checklist

- [x] TODO 1-3 filled in
- [ ] The LED blinks: on with the `LedSwitch`, off with the lambda

**What can a function object do that a plain function can't? Use `LedSwitch` as the
example.**

> _Answer:_
> A function object can keep state between calls, because it is an object with member variables.
> `LedSwitch` remembers its pin in `pin_` and sets the pin up once, in the constructor. After that,
> `led(true)` needs no pin. You can make one switch per LED, each with its own pin. A plain function has
> no members: it would need the pin as an extra parameter on every call, or a global variable, and
> someone else must call `gpio_init()` first.

**`LedSwitch` is a normal class. What makes its objects work like a function? What does
`led(true)` really call?**

> _Answer:_
> Its member function `operator()`. If a class has one, its objects can be called with `()` like a
> function. `led(true)` really calls `led.operator()(true)`. It is `const`, so the
> `const LedSwitch led` may call it.

**Compare `LedSwitch` with the lambda from step 5. Which part of the class does
`[pin = LED_PIN]` stand for, and which part does `(bool on) { ... }` stand for?**

> _Answer:_
> The compiler turns the lambda into a class like `LedSwitch`. `[pin = LED_PIN]` stands for the
> member variable `pin_` and the constructor that sets it (`: pin_ {pin}`): an init capture makes a new
> member `pin` with the value `LED_PIN`. `(bool on) { gpio_put(pin, on); }` stands for
> `void operator()(bool on) const { gpio_put(pin_, on); }`. It is `const` too, by default.
> The lambda has no `gpio_init()` or `gpio_set_dir()`: it works only because the `LedSwitch` already
> made the pin an output.

**Attached file(s):**

> _Filename:_ `code/functor.cpp`, `code/CMakeLists.txt`

---

*Read more (optional): Beginning C++17, Chapter 18 ("Function Objects", "Basic Function
Objects", "Parameterized Function Objects", "Defining a Lambda Expression"), and
Chapter 12 ("Function Objects").*
