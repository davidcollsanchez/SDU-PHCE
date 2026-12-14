# Exercise Session 8, Homework

Do these after Exercises 1-3, in [`instructions.md`](instructions.md). Write answers in the
`_Answer:_` blocks. Commit this file and your `.cpp` files.

You need no hardware. The Serial Monitor shows the output.

---

## Exercise 4: Inheritance vs. polymorphism

**Goal:** See what inheritance gives alone, and what `virtual` adds.

The starter is [`code/devices.cpp`](code/devices.cpp). `Buzzer` derives from `Device`:

- `name()`: only in `Device`. `Buzzer` inherits it.
- `describe()`: in both, **not** `virtual`.
- `self_test()`: in both. `virtual` in `Device`, `override` in `Buzzer`.

`check(const Device& device)` calls `describe()` and `self_test()` on any `Device`.

### Instructions

1. Create a project `devices`. Copy in [`code/devices.cpp`](code/devices.cpp).
2. Fill in TODO 1: a class `Button`, like `Buzzer`.
3. Fill in TODO 2: make a `Button` and call its functions.
4. Fill in TODO 3: check `button` like `buzzer`.
5. Open the Serial Monitor, build and run. Fill in the first table.
6. In `Device`, remove `virtual` from `self_test()`. Build and read the errors.
7. Now also remove both `override`s. Build and run. Fill in the second table.
8. Put `virtual` and `override` back.

With `virtual` (step 5):

| Line | On the object | Through `check()` |
|---|---|---|
| `buzzer` `describe()` | makes a sound | a device |
| `buzzer` `self_test()` | beep | beep |
| `button` `describe()` | reads a press | a device |
| `button` `self_test()` | press me | press me |

Without `virtual` (step 7):

| Line | On the object | Through `check()` |
|---|---|---|
| `buzzer` `describe()` | makes a sound | a device |
| `buzzer` `self_test()` | beep | no test |
| `button` `describe()` | reads a press | a device |
| `button` `self_test()` | press me | no test |

### Checklist

- [x] TODO 1-3 filled in; both tables filled in
- [x] Errors read (step 6)
- [x] `virtual` and `override` back in

**Through `check()`, why does `buzzer` give a different `describe()` than on the object?
Which type picks the function: the type of the reference, or of the object?**

> _Answer:_
> `describe()` is not `virtual`, so the compiler picks it at compile time from the type it sees.
> Inside `check()` that is the type of the reference, `const Device&`, so it calls
> `Device::describe()` and prints `a device`, even for a `Buzzer`. On the object the type is
> `Buzzer`, so `Buzzer::describe()` runs.
> Non-virtual: the type of the reference (or pointer) picks the function. Virtual: the type of
> the object picks it, at run time, through the vtable. That is why `self_test()` gives `beep`
> both ways.

**What were the errors in step 6? What do they protect you from?**

> _Answer:_
> `error: 'void Buzzer::self_test() const' marked 'override', but does not override` and the
> same for `Button::self_test()`. Without `virtual` in the base, there is nothing to override.
> They protect you from a function that only looks like an override: without the error, the
> program would compile and quietly call `Device::self_test()` (`no test`) through a
> `Device&`, as the second table shows.

**What is the difference between inheritance and polymorphism in this example? Use
`name()` and `self_test()` to explain.**

> _Answer:_
> Inheritance: `Buzzer` and `Button` get `name()` from `Device` without writing it. That is
> reuse of code and data, and it works without `virtual` (step 7 too).
> Polymorphism: `check()` takes any `Device&`, and `self_test()` runs the version of the real
> object (`beep`, `press me`). One call, different behaviour per type. It needs `virtual`:
> without it (step 7), `check()` always prints `no test`. Inheritance alone does not give
> polymorphism.

**Attached file(s):**

> _Filename:_ `code/devices.cpp`

*Read more (optional): Beginning C++17, Chapter 14 ("Calling Inherited Functions",
"Virtual Functions", "Using override", "Using References to Call Virtual Functions").
Real-Time C++, Sect. 4.4 ("Dynamic Polymorphism"), pp. 69-70, and Sect. 4.5 ("The Real
Overhead of Dynamic Polymorphism"), pp. 70-71.*

---

## Exercise 5: Inheritance vs. composition and aggregation

**Goal:** Build a thermostat that has a heater and uses a sensor, instead of being a
sensor.

The starter is [`code/thermostat.cpp`](code/thermostat.cpp). `FakeSensor` and `Heater`
print a line when they are made and when they are gone.

`InheritingThermostat` is the IT variant. It **is** a `FakeSensor` (inheritance) and
**has** a `Heater` member. You write the CT variant, `ComposingThermostat`:

- It has a `Heater heater_` member. It owns the heater: **composition**.
- It gets a `FakeSensor` in its constructor and keeps `const FakeSensor& sensor_`. It
  uses the sensor, it does not own it: **aggregation**. Like `bus_` in `Shtc3`.

### Instructions

1. Create a project `thermostat`. Copy in [`code/thermostat.cpp`](code/thermostat.cpp).
2. Read `InheritingThermostat` and the IT part of `main()`.
3. Fill in TODO 1. Initialize `sensor_` in the member initializer list, like `bus_` in
   `Shtc3`.
4. Fill in TODO 2: make `ct`, make it cold and print if `ct` is heating, like for `it`.
5. Fill in TODO 3: print the sensor after `ct` is gone.
6. Open the Serial Monitor, build and run.
7. Follow the `made` and `gone` lines. Mark in the output when `it`, `ct`, their heaters and
   the sensors are made and gone.

### Checklist

- [x] TODO 1-3 filled in
- [x] Both variants print `heating: yes`
- [x] Lifetimes marked (step 7)

**In the IT variant, `main()` calls `it.set(COLD_CELSIUS)`. Why does that compile? Why is it odd
for a thermostat?**

> _Answer:_
> Because of `public` inheritance: `InheritingThermostat` is a `FakeSensor`, so all public
> members of `FakeSensor`, also `set()` and `read()`, are public members of the thermostat.
> It is odd, because a thermostat is not a temperature sensor. Anyone holding the thermostat can
> change the temperature it measures, and its interface shows sensor functions that have
> nothing to do with controlling a heater.

**When `ct` is gone, which `gone` lines print? Why is the sensor still there?**

> _Answer:_
> Only `Heater gone`. The heater is a member of `ct` (composition), so it goes with it.
> The sensor is still there because `ct` only holds a reference to it (aggregation). The sensor
> was made in `main()` outside the block, so it lives until the end of the loop body. Destroying
> a reference does not destroy the object it refers to. That is why `sensor: 18 C` still
> prints, and `FakeSensor gone` only comes at the end of the loop.

**In Exercise 2, someone writes `class Shtc3 : public I2cBus`. It would work. Why is it still wrong? What
could code that holds an `Shtc3` do then?**

> _Answer:_
> A SHTC3 is not an I2C bus: it uses one. With inheritance each `Shtc3` would contain its own
> bus and call `i2c_init()` itself, so it could not share the bus with the display.
> Code that holds an `Shtc3` could call `write()`, `read()` and `probe()` on it, to any address:
> send commands to the OLED through the sensor, or wake and sleep the SHTC3 behind
> `Shtc3`'s back. An `Shtc3` could even be passed where an `I2cBus&` is expected, so
> `hw::Ssd1306 display {sensor};` would compile.

**You want two thermostats on one sensor. Can the IT variant do it? Can the CT variant? How?**

> _Answer:_
> The IT variant cannot: each `InheritingThermostat` is its own `FakeSensor`, so two thermostats
> are two sensors. Setting one does not change the other.
> The CT variant can: make one `FakeSensor sensor;` and pass it to both,
> `ComposingThermostat living {21.0f, sensor};` and `ComposingThermostat bedroom {18.0f, sensor};`.
> Both hold a reference to the same sensor.

**Fill in for the CT variant: `ComposingThermostat` and `Heater` are composition /
aggregation. `ComposingThermostat` and `FakeSensor` are composition / aggregation. Why?**

> _Answer:_
> `ComposingThermostat` and `Heater`: composition. The heater is a member object, owned by the
> thermostat, made and gone with it.
> `ComposingThermostat` and `FakeSensor`: aggregation. The thermostat only holds a reference, the
> sensor is made outside, lives longer and can be shared.

**What is the difference between inheritance, aggregation and composition? Give one
example of each from this session.**

> _Answer:_
> Inheritance (is-a): the class is a kind of the base and gets its interface, e.g.
> `Potentiometer` is an `AdcSensor`, which is a `Sensor`.
> Composition (owns, has-a): a member object that lives and dies with the owner, e.g.
> `buffer_` in `Ssd1306`, or `heater_` in `ComposingThermostat`.
> Aggregation (uses-a): a reference or pointer to an object that someone else owns and that can
> be shared, e.g. `bus_` in `Shtc3` and `Ssd1306`, or `sensor_` in `ComposingThermostat`.

**Attached file(s):**

> _Filename:_ `code/thermostat.cpp`

---

*Read more (optional): Beginning C++17, Chapter 13 ("Inheritance vs. Aggregation",
"Destructors Under Inheritance", "The Order in Which Destructors Are Called"). Real-Time
C++, Sect. 4.7 ("Class Relationships"), pp. 72-74.*
