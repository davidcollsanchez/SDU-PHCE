# Exercise Session 8

Work through the exercises in order. Write answers in the `_Answer:_` blocks. Commit this
file and your `.cpp` and `.h` files.

Exercises 1-3 are for the session. Exercises 4 and 5 are homework.
See [`homework.md`](homework.md).

---

## Exercise 1: A family of sensors

**Goal:** Read the pot, the light sensor, the chip's temperature and the button through
one base class, `Sensor`.

### Instructions

1. Create a project `sensors`. Copy all files from [`code/sensors/`](code/sensors/) into it.
   `sensors.cpp` replaces the generated one.
2. In `CMakeLists.txt`, add `adc_sensor.cpp`, `analog_sensors.cpp` and `button.cpp` to
   `add_executable(sensors ...)`. Add `hardware_adc` to `target_link_libraries`.
3. Read `sensor.h`, `adc_sensor.h`, `analog_sensors.h` and `button.h`. Find what each class
   adds.
4. Read `Potentiometer::read()` in `analog_sensors.cpp`. Fill in TODO 1 the same way. Less
   light gives a higher raw value, so turn it around.
5. Fill in TODO 2 in `sensors.cpp`, in `print_sensor()`.
6. Fill in TODO 3 in `sensors.cpp`. `sensors` holds pointers: use `*sensor` to get the
   object.
7. Open the Serial Monitor, build and run. Turn the knob. Cover the light sensor. Press
   the button.
8. In `analog_sensors.h`, remove `const` from `float read() const override;` in
   `LightSensor`. Build and read the **first** error. Put `const` back.

### Checklist

- [x] TODO 1-3 filled in; all four sensors print
- [ ] The light value goes down when you cover the sensor
- [x] Error read (step 8)

**`Potentiometer` has no `name()`, but `sensor.name()` works for it. Where does it come
from? Which functions does `Potentiometer` write itself?**

> _Answer:_
> `name()` comes from the base class `Sensor`. It is public there, and `Potentiometer` derives
> from `AdcSensor`, which derives from `Sensor` (both `public`), so `Potentiometer` inherits it.
> The name itself goes up through the constructors: `Potentiometer` passes `"Potentiometer"` to
> `AdcSensor`, which passes it to `Sensor`, which stores it in `name_`.
> `Potentiometer` only writes its constructor, `read()` and `unit()`. `read()` and `unit()` are
> the pure virtual functions of `Sensor`, which it must override. `read_raw()` comes from
> `AdcSensor`.

**`print_sensor()` only knows `const hw::Sensor&`. How does it call the right `read()`?
Could it call `read_raw()`? Why not?**

> _Answer:_
> `read()` is `virtual` in `Sensor`. A call through a base class reference is decided at run
> time: the object carries a pointer to the table of virtual functions (vtable) of its real
> class, so `sensor.read()` runs `LightSensor::read()` for the light sensor, `Button::read()` for
> the button, and so on. `print_sensor()` itself does not know the real type.
> It cannot call `read_raw()`. The compiler only knows the static type `const hw::Sensor&`, and
> `Sensor` has no `read_raw()`: it is declared in `AdcSensor`. It is also `protected`, so only
> code inside a derived class can call it. And a `Button` has no `read_raw()` at all.

**What was the first error in step 8? Without the word `override`, what would the
compiler have said, and where?**

> _Answer:_
> `error: 'float hw::LightSensor::read()' marked 'override', but does not override`, in
> `analog_sensors.h`, on the line of `read()`. Without `const` it has a different signature, so
> it is a new function, not the one from `Sensor`.
> Without `override` the header compiles: `float read();` is just a new non-const function that
> hides `Sensor::read() const`. The errors come later and somewhere else:
> in `sensors.cpp`, `cannot declare variable 'light' to be of abstract type 'hw::LightSensor'`
> (note: `'virtual float hw::Sensor::read() const'` is still pure), and in
> `analog_sensors.cpp`, `no declaration matches 'float hw::LightSensor::read() const'`. With
> `override` the error is right where the mistake is.

**`Button` is not an `AdcSensor`. What did `main()` need to print it with the others? Did
`print_sensor()` change?**

> _Answer:_
> Only an object and its address: `const hw::Button button {BUTTON_PIN};` and `&button` in the
> array of `const hw::Sensor*`. That works because `Button` derives from `Sensor` and overrides
> `read()` and `unit()`, so a `Button*` converts to a `Sensor*`.
> `print_sensor()` did not change. It only uses the `Sensor` interface (`name()`, `read()`,
> `unit()`), so it works for any new kind of `Sensor` without being touched.

**Attached file(s):**

> _Filename:_ `code/sensors/analog_sensors.cpp`, `code/sensors/sensors.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 13 ("Inheritance in Classes", "Deriving
Classes", "protected Members of a Class", "Constructors in a Derived Class"), and Chapter
14 ("Using a Base Class Pointer", "Virtual Functions", "Using override", "Pure Virtual
Functions", "Abstract Classes"). Real-Time C++, Sect. 4.3 ("Inheritance"), pp. 67-68,
Sect. 4.4 ("Dynamic Polymorphism"), pp. 69-70, and Sect. 4.6 ("Pure Virtual and
Abstract"), pp. 71-72.*

---

## Exercise 2: The SHTC3 over I2C

**Goal:** Read temperature and humidity from the SHTC3, with the I2C bus handed to it.

### Instructions

1. Create a project `climate`. Copy all files from [`code/climate/`](code/climate/) into
   it. `climate.cpp` replaces the generated one.
2. In `CMakeLists.txt`, add `i2c_bus.cpp` and `shtc3.cpp` to `add_executable(climate ...)`.
   Add `hardware_i2c` to `target_link_libraries`.
3. Read `i2c_bus.h` and `shtc3.h`. Find the constructor of `Shtc3` and the member `bus_`.
   In `climate.cpp`, find where the bus goes into the sensor.
4. Open the Serial Monitor, build and run. `scan()` prints the address of each device.
   Write them down.
5. Fill in TODO 1 in `shtc3.cpp`: `bus_.read(ADDRESS, result.data(), result.size())`.
6. Fill in TODO 2 in `shtc3.cpp`: `T = -45 + 175 * raw / FULL_SCALE` (°C) and
   `RH = 100 * raw / FULL_SCALE` (%).
7. Fill in TODO 3 in `climate.cpp`. Build and run. Breathe on the sensor.
8. In `shtc3.h`, change `ADDRESS` to `0x71`. Build and run. Put `0x70` back.

### Checklist

- [x] TODO 1-3 filled in
- [ ] The scan shows the devices
- [ ] Temperature and humidity print; breath makes the humidity go up
- [ ] Wrong address tried (step 8)

**Which addresses did the scan find? Which one is the SHTC3? What could the other one
be?**

> _Answer:_
> `0x3c` and `0x70`. `0x70` is the SHTC3 (`Shtc3::ADDRESS`). `0x3c` is the other device on the
> same bus, the SSD1306 OLED display (`Ssd1306::ADDRESS` in Exercise 3).

**What did step 8 print? Which function reported the problem?**

> _Answer:_
> `measure failed`, every 2 seconds, and the scan only shows `0x3c`. Nobody answers at `0x71`,
> so the SHTC3 is never woken. `I2cBus::write()` gets no acknowledge (ACK) and returns `false`,
> so `Shtc3::send_command(WAKE_UP)` returns `false`, and `Shtc3::measure()` returns `false`.
> `main()` sees that and prints `measure failed`. The program keeps running: the bus has a
> timeout, so it does not hang.

**Why does `main()` make the bus, and not `Shtc3`'s constructor? What goes wrong if each
device makes its own `I2cBus`?**

> _Answer:_
> There is one I2C controller (`i2c0`) on GP4 and GP5, and several devices share it (SHTC3 and
> OLED). The bus belongs to the board, not to one device, so `main()` makes it once and hands a
> reference to each device (it is injected through the constructor).
> If each device made its own `I2cBus`, each constructor would call `i2c_init()` and
> `gpio_set_function()` again on the same controller and pins. The second one resets the
> hardware the first one is using, can pick another speed, and runs `clear_bus()`, which toggles
> the pins while another device may be in the middle of a transfer. There would be no single
> owner, and each device would also have to know the pins and the controller.

**Attached file(s):**

> _Filename:_ `code/climate/shtc3.cpp`, `code/climate/climate.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 13 ("Inheritance vs. Aggregation"), and
Chapter 11 ("Using a Member Initializer List"). Real-Time C++, Sect. 4.7 ("Class
Relationships"), pp. 72-74.*

---

## Exercise 3: Text on the OLED

**Goal:** Show the temperature and humidity on the OLED, with the same bus.

### Instructions

1. Create a project `climate_display`. Copy all files from
   [`code/climate_display/`](code/climate_display/) into it. `climate_display.cpp` replaces
   the generated one. Copy your `i2c_bus.h`, `i2c_bus.cpp`, `shtc3.h` and `shtc3.cpp` from
   Exercise 2. Don't copy `climate.cpp`.
2. In `CMakeLists.txt`, add `i2c_bus.cpp`, `shtc3.cpp` and `ssd1306.cpp` to
   `add_executable(climate_display ...)`. Add `hardware_i2c` to `target_link_libraries`.
3. Read `ssd1306.h`. Compare its constructor and its `bus_` with `Shtc3`. In
   `climate_display.cpp`, find where the bus goes into both devices.
4. Fill in TODO 1 in `ssd1306.cpp`, in `show()`. Send all of `buffer_` with one
   `bus_.write()`, like `Shtc3::send_command()`.
5. Fill in TODO 2 in `climate_display.cpp`.
6. Open the Serial Monitor, build and run. Breathe on the sensor and watch the OLED.

### Checklist

- [ ] TODO 1 and 2 filled in; the OLED shows temperature and humidity

**Comment out `display.show()` and run. What does the screen show? Why do drawing and
sending happen in two steps?**

> _Answer:_
> The screen does not change. It keeps the last image it got (after a reset, the old one; after
> a power-up, random dots or nothing). `clear()` and `draw_text()` only change `buffer_`, a copy
> of the screen in the Pico's RAM. Nothing goes over the bus until `show()` sends it.
> Two steps, because sending is slow: the whole screen is 1025 bytes, about 100 ms at 100 kHz,
> while drawing in RAM is very fast. So the whole frame is built first and sent in one transfer.
> The screen never shows a half-drawn frame (for example right after `clear()`, which would
> flicker), and each byte is sent only once per frame.

**`Shtc3` and `Ssd1306` both hold an `I2cBus&`. Should they share a base class, like the
sensors in Exercise 1? Should `Ssd1306` derive from `Sensor`? Why?**

> _Answer:_
> They could share a small base like `I2cDevice` with `bus_`, the address and a `write` helper,
> but it is not needed. A base class is worth it when code wants to treat them the same, like
> `print_sensor()` with all `Sensor`s. No code uses "any I2C device". Both *use* a bus: that is
> a has-a/uses-a relation, already shown by the `I2cBus&` member, not an is-a.
> `Ssd1306` must not derive from `Sensor`. A display is not a sensor: it measures nothing. It
> would have to write a meaningless `read()` and `unit()`, it could be put into the `sensors`
> array, and `print_sensor()` would print nonsense for it.

**`Ssd1306` owns `buffer_` and only uses `bus_`. Which one is composition, which one is
aggregation?**

> _Answer:_
> `buffer_` is composition: `Ssd1306` owns it. It is a member object, made and destroyed with the
> display, and nobody else uses it.
> `bus_` is aggregation: `Ssd1306` only holds a reference. The bus is made by `main()`, lives
> longer than the display, and is shared with `Shtc3`. Destroying the display does not destroy
> the bus.

**Attached file(s):**

> _Filename:_ `code/climate_display/ssd1306.cpp`, `code/climate_display/climate_display.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 13 ("Inheritance vs. Aggregation").
Real-Time C++, Sect. 4.7 ("Class Relationships"), pp. 72-74: is-a, has-a and uses-a.*

Exercises 4 and 5 continue in [`homework.md`](homework.md).
