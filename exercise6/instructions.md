# Exercise Session 6

Work through the exercises in order. Write answers in the `_Answer:_` blocks. Commit this
file and your `.cpp` and `.h` files.

Exercises 1-3 are for the session. Exercises 4 and 5 are homework.
See [`homework.md`](homework.md).
The homework draws diagrams in [draw.io](https://app.diagrams.net).

Create projects like in Session 5. Use **New Pico Project** → **C/C++**. Pick board
**Pico W**. Tick **Generate C++ code** and **Console over UART**.

All three exercises build the same program: the pot sets how bright the red LED glows.
Exercise 1 writes it with plain functions. Exercises 2 and 3 rewrite it with classes.

---

## Exercise 1: Dimming the LED with PWM

**Goal:** Set the LED brightness with the potentiometer, using PWM.

In Session 5 the ADC turned a voltage into a number. Now we go the other way: a number
into a brightness.

PWM (pulse-width modulation) and the duty cycle are from the lecture.
The Pico has PWM hardware. It has a counter. The counter counts 0, 1, 2, ... up to a
number called `wrap`, then starts at 0 again. One full round is one period. The pin is
high while the counter is below `level`, and low for the rest of the round.

Example with `wrap` 9 and `level` 3: the counter counts 0 to 9, which is 10 counts per
period. The pin is high for 0, 1 and 2, and low for 3 to 9. That is 3 of 10 counts, so a
30% duty cycle.

```
counter: 0 1 2 3 4 5 6 7 8 9 0 1 2 3 ...
pin:     ‾ ‾ ‾ _ _ _ _ _ _ _ ‾ ‾ ‾ _ ...
```

So the duty cycle is `level / (wrap + 1)`. The counter steps once per tick of the system
clock, so it goes round many thousands of times a second. A question below works out how
often. The hardware does all this by itself. The CPU only sets `level`.

The PWM hardware has 8 slices. Each slice drives two pins. `pwm_gpio_to_slice_num()` gives
the slice that drives a pin.

The ADC gives 12 bits (0 to 4095). We use `wrap` 255, so `level` goes from 0 to 255:
8 bits. In Session 5 you used `raw >> 3` to get 9 bits. Here `>> 4` drops 4 bits: 12 - 4 = 8.

At `level` 255 the pin is high for 255 of 256 counts. It is still low for one. To keep it
high all the time, `level` must be above `wrap`. The starter does this for you: at the top
level it sets `FULL_ON_LEVEL`, which is `wrap + 1`. So the knob goes from off to fully on.
That is why `level` prints 256, not 255, with the knob fully right.

### Instructions

1. Create a project `pwm_led`. Copy in [`code/pwm_led.cpp`](code/pwm_led.cpp). In
   `CMakeLists.txt`, add `hardware_adc` and `hardware_pwm` to `target_link_libraries`.
2. Fill in TODO 1. `gpio_set_function()` hands a pin to a piece of hardware.
3. Fill in TODO 2 with `pwm_set_wrap()`.
4. Fill in TODO 3. Shift `raw` right with `>>`, by `ADC_TO_PWM_SHIFT` bits, like
   `raw >> 3` in Session 5. Open the Serial Monitor, build and run. Turn the knob fully
   both ways. Fill in the table.
5. Set `PWM_WRAP` to `4095` and `ADC_TO_PWM_SHIFT` to `0`. Rebuild. Turn the knob slowly
   near the dark end. Compare with 8 bits.

| Knob | `raw` | `level` | duty cycle |
|---|---|---|---|
| fully left | 14 | 0 | 0 % |
| middle | 2206 | 137 | 53.5 % |
| fully right | 4092 | 256 | 100 % |

### Checklist

- [x] TODO 1, 2 and 3 filled in; the knob dims the LED
- [x] Table filled in
- [x] 12-bit version tried (step 5)

**Why shift by 4? What would shifting left do?**

> _Answer:_
> The ADC gives 12 bits (0–4095), but with `wrap` 255 the PWM only takes 8 bits (0–255).
> `>> 4` drops the 4 lowest bits, the same as dividing by 16: 4095 >> 4 = 255. Shifting left
> multiplies by 16 instead (4095 << 4 = 65520). Every `raw` from 16 up then gives a `level` of
> 256 or more, which is above `wrap`, so the LED would be fully on for almost the whole knob.

**The system clock runs at 125 MHz. One period is `wrap + 1` counts. How many periods
per second with `wrap` 255? Could you see it blink?**

> _Answer:_
> 125 000 000 / (255 + 1) = 125 000 000 / 256 ≈ 488 000 periods per second (≈ 488 kHz).
> No. The eye stops seeing flicker at around 50–100 Hz. At 488 kHz the eye just averages the on
> and off time, so the LED looks dimmer, not blinking.

**What changed with 12 bits in step 5? Why?**

> _Answer:_
> With `wrap` 4095 there are 4096 levels instead of 256, so one step is 16 times smaller
> (0.024 % instead of 0.39 % duty cycle). Near the dark end the 8-bit version gets brighter in
> visible jumps (level 1 → 2 doubles the brightness, and the eye notices changes most in the
> dark). The 12-bit version fades in smoothly. The cost: the ADC noise (≈ 10 steps) now goes
> straight into `level`, so `level` jitters instead of standing still. The PWM frequency drops to
> 125 MHz / 4096 ≈ 30.5 kHz, still far too fast to see. Fully right, `raw` is about 4092, never
> 4095, so the LED stays at 99.9 % and never reaches `FULL_ON_LEVEL`.

**Attached file(s):**

> _Filename:_ `code/pwm_led.cpp`

*Read more (optional): Real-Time C++, Sect. 9.4 ("A Software PWM Template Class"),
pp. 181-185: the counter, the duty cycle and PWM hardware. Sect. 4.1 ("Object Oriented
Programming"), pp. 61-66: an LED dimmed by a PWM signal.*

---

## Exercise 2: One class does everything

**Goal:** Put the dimmer into one class. Then see why one class is too much.

You used structs in Session 4 (`Toggler`). They held only data. You also saw a class in
Session 3: `LedController`. Now we write our own.

A member initializer list sets the member variables before the body runs:
`Dimmer(std::uint32_t led_pin, std::uint32_t pot_pin) : led_pin_ {led_pin}, ...`. You saw one in Session 3:
`: pin_(pin)`. We use `{}` now, like for other variables. Beginning C++17 says: prefer it
to assigning in the body. Keep the order of the class.

A local object is destroyed, and its destructor runs, at the `}` of its block.

A `const` member function promises not to change the object. Only `const` member
functions can be called on a `const` object, or through a reference-to-`const`
(Session 4: `const Note&`).

Member variables end in `_` here, like `pin_` in Session 3. Then they don't clash with
parameter names.

### Instructions

1. Create a project `dimmer_class`. Copy in [`code/dimmer_class.cpp`](code/dimmer_class.cpp).
   Add `hardware_adc` and `hardware_pwm` like in Exercise 1.
2. Fill in TODO 1. The syntax is in the intro above: `: led_pin_ {led_pin}, ...`.
   Read the constructor body: it is the setup from Exercise 1, with the member variables
   instead of the global constants.
3. Fill in TODO 2. It is like `update()`, but it only returns `level_`.
4. Fill in TODO 3. Open the Serial Monitor, build and run. For 10 seconds the knob dims the
   LED. Then watch the last lines and the LED.
5. Remove `const` from `level()`. Build and read the error. Then put `const` back.
6. List every job `Dimmer` does. Then imagine a second LED on another pin, set by the
   light sensor on GP27. Could you reuse `Dimmer` for it?

### Checklist

- [x] TODO 1-3 filled in; the knob dims the LED
- [x] Destructor seen: LED off, `Dimmer destroyed` printed
- [x] `const` error read (step 5)
- [x] Jobs of `Dimmer` listed (step 6)

**In what order did `Dimmer created`, `Dimmer destroyed` and `main() is done` print?
Why there?**

> _Answer:_
> `Dimmer created` first, then the 100 `raw … level …` lines and `last level …`, then
> `Dimmer destroyed`, then `main() is done`. The constructor runs when `dimmer` is created at
> the start of the inner block. The destructor runs by itself when `dimmer` goes out of scope,
> at the `}` that closes that block, and switches the LED off. `main() is done` is printed after
> that block, so it comes last.

**What was the error in step 5? Why does `print_level()` need `level()` to be `const`?**

> _Answer:_
> `error: passing 'const Dimmer' as 'this' argument discards qualifiers [-fpermissive]`, with
> the note `in call to 'uint16_t Dimmer::level()'`. `print_level()` gets a `const Dimmer&`, so
> the object is read-only there. Only `const` member functions promise not to change the
> object, so only they can be called on it. Without `const` the compiler has to assume
> `level()` might change `level_`.

**Which jobs does `Dimmer` do? What goes wrong with a second `Dimmer` on GP27?**

> _Answer:_
> Jobs: (1) set up the ADC and pick the pot's input, (2) set up the PWM pin, slice and wrap,
> (3) read the pot, (4) turn `raw` into a `level` (the shift and the full-on fix), (5) set the
> LED, (6) print, (7) switch the LED off in the destructor.
> A second `Dimmer` on GP27: `adc_select_input()` only runs in the constructor, and the Pico has
> one ADC. The input chosen last (GP27) stays selected, so both `update()`s read the light
> sensor and the pot is ignored. `adc_init()` also runs twice, and the rule doesn't fit the light
> sensor (about 430–1300 instead of 0–4095, and darker = higher). Everything is in one class, so
> you can't reuse only the LED part or only the sensor part.

**Attached file(s):**

> _Filename:_ `code/dimmer_class.cpp`

*Read more (optional): Beginning C++17, Chapter 11 ("Classes and Object-Oriented
Programming", "Defining a Class", "Constructors", "Using a Member Initializer List",
"const Objects and const Member Functions", "Destructors"). Real-Time C++, Sect. 4.2
("Objects and Encapsulation"), pp. 66-67, and Sect. 4.9 ("Constant Methods"), pp. 75-79.*

---

## Exercise 3: Many classes, many files

**Goal:** Split the dimmer into three classes in their own files, in namespaces.

Each class gets one job:

- `PwmLed`: an LED on a PWM pin. It knows only PWM.
- `Potentiometer`: a pot on an ADC pin. It knows only the ADC.
- `Application`: uses a pot and an LED. It knows only the rule "pot sets brightness".

Each class has a header file (`.h`) and a source file (`.cpp`). The header holds the class
definition. Any file that uses the class includes it. The source file holds the member
function bodies. There, each name gets the class in front: `hw::PwmLed::set_level()`.
`#ifndef` at the top of a header stops it being included twice.

Namespaces and `static` members are from the lecture. `PwmLed` and `Potentiometer` live
in `namespace hw`, `Application` in `namespace app`. A namespace without a name keeps its
contents inside one `.cpp` file. `PwmLed::MAX_LEVEL` is a `static` member.
One folder per namespace is usual; here all files share one, to keep it simple.

`Application` holds references to the pot and the LED. It uses them but does not own them.
`main()` creates them and hands them over.

### Instructions

1. Create a project `dimmer_multi`. Copy all files from
   [`code/dimmer_multi/`](code/dimmer_multi/) into it. `dimmer_multi.cpp` replaces the
   generated one.
2. In `CMakeLists.txt`, add the three new `.cpp` files to `add_executable(...)`:
   `add_executable(dimmer_multi dimmer_multi.cpp pwm_led.cpp potentiometer.cpp application.cpp)`
   Add `hardware_adc` and `hardware_pwm` like before.
3. Read the three headers. Find each class's public functions and its namespace.
4. Read `pwm_led.cpp`. Compare it with `Dimmer` from Exercise 2. Then fill in TODO 1 in
   `potentiometer.cpp`. In the constructor of `Dimmer`, `adc_select_input()` picks the
   input.
5. Fill in TODO 2 in `application.cpp`. Open the Serial Monitor, build and run. It should
   work like Exercise 1.
6. In `dimmer_multi.cpp`, remove the `hw::` from `hw::PwmLed led`. Build and read the
   **first** error. Then put `hw::` back.
7. Go back to step 6 of Exercise 2. Which classes could you reuse now for the light-sensor
   LED?

### Checklist

- [x] All files added; the project builds
- [x] TODO 1 and 2 filled in; the knob dims the LED
- [x] Namespace error read (step 6)
- [x] Reuse question answered (step 7)

**Why does `Potentiometer::read()` select its input every time? What would break without
it, with two pots?**

> _Answer:_
> The Pico has one ADC with a multiplexer. The selected input is a setting of that one ADC,
> not of the object. Without the select, `read()` reads whatever input was selected last. With
> two pots, both objects would read the same pin. Selecting in every `read()` makes each object
> read its own pin, whatever other objects did before.

**What was the first error in step 6? What did the compiler suggest?**

> _Answer:_
> `error: 'PwmLed' was not declared in this scope; did you mean 'hw::PwmLed'?`
> `PwmLed` only exists inside `namespace hw`, and `main()` is in the global namespace, so the
> plain name is not found. The compiler suggested `hw::PwmLed`.

**`ADC_TO_PWM_SHIFT` sits in a namespace without a name in `application.cpp`. Who can use
it?**

> _Answer:_
> Only code in `application.cpp`. A namespace without a name gives its contents internal
> linkage: no other `.cpp` file can see `ADC_TO_PWM_SHIFT`, and another file can have its own
> `ADC_TO_PWM_SHIFT` without a clash.

**`MAX_LEVEL` is `static`. How can you write `hw::PwmLed::MAX_LEVEL` without any `PwmLed`
object? Where could `Application` use it?**

> _Answer:_
> A `static` member belongs to the class, not to one object. There is one copy, shared by all
> `PwmLed` objects, and it exists even when no object does, so you reach it through the class
> name with `::`. It is also `constexpr`, so it is a compile-time constant. `Application` could
> use it instead of the fixed shift:
> `raw * hw::PwmLed::MAX_LEVEL / hw::Potentiometer::MAX_VALUE`. Then the maths still works if
> the LED or ADC range changes.

**For the light-sensor LED, which classes can you reuse as they are? What would you
change?**

> _Answer:_
> `PwmLed` as it is, with another pin. `Potentiometer` as it is too: it only reads an ADC pin,
> so `hw::Potentiometer light {27};` works, because `read()` selects its own input (a better
> name would be `AnalogInput`). What changes is the rule in `Application`: the light sensor gives
> about 430–1300 and darker = higher, so it needs a new application class (or another mapping),
> and one loop that updates both pairs, because `run()` never returns.

**Attached file(s):**

> _Filename:_ `code/dimmer_multi/dimmer_multi.cpp`, `code/dimmer_multi/pwm_led.h`, `code/dimmer_multi/pwm_led.cpp`, `code/dimmer_multi/potentiometer.h`, `code/dimmer_multi/potentiometer.cpp`, `code/dimmer_multi/application.h`, `code/dimmer_multi/application.cpp`

*Read more (optional): Beginning C++17, Chapter 10 ("Namespaces"). Chapter 11
("Defining Functions and Constructors Outside the Class", "Static Members of a Class").
Real-Time C++, Sect. 3.4 ("Organization with Namespaces"), pp. 39-41, and Sect. 4.7
("Class Relationships"), pp. 72-74.*

Exercises 4 and 5 continue in [`homework.md`](homework.md).
