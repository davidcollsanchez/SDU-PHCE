# Exercise Session 9

Work through the exercises in order. Write answers in the `_Answer:_` blocks. Commit this
file and your `.cpp` and `.h` files.

Exercises 1-3 are for the session. Exercises 4 and 5 are homework.
See [`homework.md`](homework.md).

---

## Exercise 1: A progress bar from widgets

**Goal:** Show how far the pot is turned as a `ProgressBar`, built from a `Label` and two
`Rectangle`s.

### Instructions

1. Create a project `gui`. Copy the files inside [`code/oled/`](code/oled/) and
   [`code/gui/`](code/gui/) into the project folder, next to `CMakeLists.txt`. Copy the
   files, not the two folders: the project has no subfolders. `gui.cpp` replaces the
   generated one.
2. In `CMakeLists.txt`, add `i2c_bus.cpp`, `ssd1306.cpp`, `shape.cpp`, `text.cpp` and
   `progress_bar.cpp` to `add_executable(gui ...)`. Add `hardware_i2c` and `hardware_adc`
   to `target_link_libraries`.
3. Read `widget.h`, `shape.h`, `text.h` and `progress_bar.h`. Find what each class adds.
4. Fill in TODO 1 in `shape.cpp`: `display.draw_rect(x, y, width, height, filled)`. Get
   the values with `x()`, `y()`, `width()` and `height()`.
5. Fill in TODO 2 in `progress_bar.cpp`, in `draw()`. Each part has its own `draw()`.
6. Fill in TODO 3 in `gui.cpp`.
7. Build and run. Turn the knob.

### Checklist

- [x] TODO 1-3 filled in
- [ ] The bar and the number follow the knob, from 0 % to 100 %

**Write down each class in the `gui` namespace and its base class. Which of them can't
be made as an object? Why?**

> _Answer:_
> `Widget`: no base class. `Shape`: `Widget`. `Rectangle`: `Shape`. `Text`: `Widget`. `Label`: `Text`.
> `ProgressBar`: `Widget`. `Screen` is in `gui` too, but it has no base class: it is not a widget, it draws
> widgets on the display.
> `Widget`, `Shape` and `Text` can't be made as objects. They are abstract: `draw()` is pure virtual
> (`= 0`) in `Widget`, and `Shape` and `Text` don't override it, so they are still abstract. Their
> constructors are also `protected`, so only a derived class can make one.
> `Rectangle`, `Label`, `ProgressBar` and `Screen` can be made.

**`ProgressBar` and `Widget`, `ProgressBar` and `Label`: which pair is inheritance, which
is composition? Why does `ProgressBar` not derive from `Rectangle`?**

> _Answer:_
> `ProgressBar` and `Widget` is inheritance: `class ProgressBar : public Widget`, a progress bar is a widget
> (is-a), and it can go in the `widgets` array.
> `ProgressBar` and `Label` is composition: `label_` is a member object that the bar owns (has-a). It is
> made and destroyed with the bar. The same for `border_` and `fill_`.
> `ProgressBar` is not a rectangle: it is made of a label and two rectangles. As a `Rectangle` it would
> have the `width()`, `height()` and `set_size()` of one rectangle, but which one: the border or the
> fill? `set_size()` would change a size that `draw()` doesn't use, and it would still need a second
> rectangle and a label as members. So it is a `Widget` that has a `Label` and two `Rectangle`s.

**`Rectangle::draw()` uses `x()`, not `x_`. Why?**

> _Answer:_
> `x_` is `private` in `Widget`. Private members can only be used inside `Widget` itself, not in a derived
> class, so `x_` in `Rectangle::draw()` gives `'x_' is private within this context`. `x()` is a public
> getter of `Widget`, and `Rectangle` inherits it. The same for `width()` and `height()` from `Shape`.
> So each class keeps its own data safe, and a derived class only uses its public interface.

**The loop in `main()` only knows `const gui::Widget*`. How many `draw()` functions run
for one frame? Name them.**

> _Answer:_
> 5 widget `draw()` calls of 3 different functions:
> 1. `Label::draw()` for `title`
> 2. `ProgressBar::draw()` for `bar`, which calls:
> 3. `Label::draw()` for `label_` (the "42 %")
> 4. `Rectangle::draw()` for `border_`
> 5. `Rectangle::draw()` for `fill_` (at 0 % it runs, but `draw_rect()` draws nothing for a width of 0)
> The loop only picks 1 and 2 through the vtable, because it only knows `const gui::Widget*`. Inside
> `ProgressBar::draw()` the members are real objects of known types, so 3 to 5 are known when the
> program is built. `Screen::draw()` also runs twice: it is the wrapper that calls `widget.draw(display_)`.

**Attached file(s):**

> _Filename:_ `code/gui/shape.cpp`, `code/gui/progress_bar.cpp`, `code/gui/gui.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 13 ("Inheritance vs. Aggregation",
"Constructors in a Derived Class"), and Chapter 14 ("Virtual Functions", "Pure Virtual
Functions", "Abstract Classes"). Real-Time C++, Sect. 4.4 ("Dynamic Polymorphism"),
pp. 69-70, and Sect. 4.7 ("Class Relationships"), pp. 72-74.*

---

## Exercise 2: `virtual` or a template

**Goal:** Draw the widgets with a function template, and measure it against the
`virtual` method.

### Instructions

1. Create a project `dispatch`. Copy [`code/dispatch/dispatch.cpp`](code/dispatch/dispatch.cpp)
   into the project folder, next to `CMakeLists.txt`: it replaces the generated one. From
   your `gui` project folder, copy all `.h` and `.cpp` files to the same place, except
   `gui.cpp`.
2. In `CMakeLists.txt`, add the same five `.cpp` files to `add_executable(dispatch ...)`.
   Add `hardware_i2c` to `target_link_libraries`.
3. In `screen.h`, add this to `Screen`, below `draw()`:

   ```cpp
   template <typename... Widgets>
   void draw_all(const Widgets&... widgets)
   {
       (widgets.draw(display_), ...);
   }
   ```

   `typename... Widgets` stands for any number of types. The line in the body makes one
   `draw()` call for each argument, in order: `draw_all(a, b)` becomes
   `a.draw(display_), b.draw(display_)`.
4. In `dispatch.cpp`, read the loop that fills `dynamic_us`. `time_us_32()` gives the
   microseconds since the Pico started. Dispatch means picking which `draw()` runs.
   Dynamic: decided at run time, with `virtual`. Static: decided at compile time.
5. Fill in TODO 1: one call of `screen.draw_all()` with the three widgets.
6. Open the Serial Monitor, build and run. Fill in the tables.
7. Find the class `Dot` in `dispatch.cpp`. It has no base class. Fill in TODO 2. Build and
   run. Find the dot on the screen, right of the countdown text.
8. Add `&dot` to `widgets` and make `WIDGET_COUNT` 4. Build and read the **first** error.
   Take `&dot` out and put 3 back.

| | Dynamic: loop over `widgets` | Static: `draw_all()` |
|---|---|---|
| Time for 1000 frames (us) | ⏳ on the board | ⏳ on the board |
| Time for one frame (us) | ⏳ on the board | ⏳ on the board |

| | `Rectangle` | `Label` | `ProgressBar` |
|---|---|---|---|
| `sizeof` (bytes) | 24 | 36 | 100 |

### Checklist

- [x] `draw_all()` added; TODO 1-2 filled in
- [ ] Both tables filled in
- [ ] The dot shows on the screen during the countdown
- [x] Error read (step 8)

**How big is the difference for one frame? Is `virtual` expensive in this program? Where
does the time of a frame go?**

> _Answer:_
> One frame is 3 widgets. The difference between the two ways is a few instructions per frame (3 calls
> through the vtable: load the vptr, load the function address, jump), so the two times are almost
> the same (expect well under 1 %). `virtual` is not expensive here.
> The time goes into the pixels. `draw_rect()` calls `draw_pixel()` for every border pixel: the frame
> is 2 * 128 + 2 * 64 = 384 calls, the bar's border 2 * 112 + 2 * 16 = 256 calls, and each one does a
> bounds check, a divide, a modulo and a bit mask. The text copies 5 bytes per character. That is
> hundreds of times more work than 3 indirect calls. Not timed at all: `show()` sends 1025 bytes over
> I2C, about 100 ms, far longer than drawing one frame.
> In the Debug build `draw_all()` even uses the vtable too: `draw()` is still `virtual` and called
> through a `const Label&`, so the compiler makes the same indirect call (`ldr`, `ldr`, `blx` in the
> disassembly). In a Release build (`-O2`/`-O3`) it inlines `draw_all()` into `main()`, sees the
> real objects and calls `Label::draw()`, `ProgressBar::draw()` and `Rectangle::draw()` directly.

**What was the error in step 8? Why can `draw_all()` draw a `Dot`, but `widgets` can't
hold one?**

> _Answer:_
> `dispatch.cpp: error: cannot convert 'const Dot*' to 'const gui::Widget*' in initialization`, on the
> line of `widgets`.
> `Dot` has no base class, so a `Dot*` can't turn into a `Widget*`. An array has one element type, and
> here it is `const gui::Widget*`: only pointers to classes that derive from `Widget` fit.
> `draw_all()` is a template. It needs no base class: the compiler makes a version for `Dot` and writes
> `dot.draw(display_)` in it. That works for any type that has a `draw(hw::Ssd1306&) const`. It only
> checks this when the program is built.

**`draw_all()` is called with `(title, bar, frame)` and with `(dot)`. How many functions
does the compiler make from the template? What are their parameters?**

> _Answer:_
> Two:
> - `draw_all<gui::Label, gui::ProgressBar, gui::Rectangle>(const gui::Label&, const gui::ProgressBar&,
>   const gui::Rectangle&)` from `draw_all(title, bar, frame)`
> - `draw_all<Dot>(const Dot&)` from `draw_all(dot)`
> Each different list of types makes a new function. The 1000 calls in the loop and the call in the
> countdown use the same list, so they share the first one. In the Debug build both names are in
> the `.elf`; in a Release build they are inlined into `main()`.

**What can the loop over `widgets` do that `draw_all()` can't?**

> _Answer:_
> The loop works with a list that is decided while the program runs. The array of `const gui::Widget*`
> can hold any mix of widgets, and it can be changed: show other widgets on another page, add a new
> kind of widget without changing the loop, or pass the list to a function that doesn't know the types.
> `draw_all()` needs every type and the number of widgets when the program is built. It can't keep "all
> widgets" in one variable, and it can't pick one at run time.

**Attached file(s):**

> _Filename:_ `code/gui/screen.h`, `code/dispatch/dispatch.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 9 ("Function Templates", "Creating
Instances of a Function Template"). Real-Time C++, Sect. 4.5 ("The Real Overhead of
Dynamic Polymorphism"), pp. 70-71, Sect. 5.3 ("Template Member Functions"), pp. 90-93,
Sect. 5.7 ("Static Polymorphism"), pp. 97-99, and Sect. 5.9 ("Variadic Templates"),
pp. 102-104.*

---

## Exercise 3: Widgets without `virtual`

**Goal:** Build the same widgets with class templates and no `virtual`, using the
Curiously Recurring Template Pattern (CRTP).

### Instructions

1. Create a project `crtp`. Copy the files inside [`code/oled/`](code/oled/) and
   [`code/crtp/`](code/crtp/) into the project folder, next to `CMakeLists.txt`. Copy the
   files, not the two folders. `crtp.cpp` replaces the generated one.
2. In `CMakeLists.txt`, add `i2c_bus.cpp`, `ssd1306.cpp`, `widgets.cpp` and
   `progress_bar.cpp` to `add_executable(crtp ...)`. Add `hardware_i2c` to
   `target_link_libraries`.
3. Read `widget.h` and `widgets.h`. Find `class Rectangle : public Shape<Rectangle>`.
   Follow `Rectangle` up: `Shape<Rectangle>` hands it on to `Widget<Rectangle>`. Search
   both files for `virtual`.
4. Fill in TODO 1 in `widget.h`, in `draw()`. `this` points to a `const Widget<Derived>`.
   Turn it into a `const Derived*` with `static_cast`. Call `draw_widget(display)` on it.
5. Fill in TODO 2 in `progress_bar.cpp`.
6. Open the Serial Monitor, build and run. Fill in the table. Take the Exercise 2 column
   from your Exercise 2 answers.

| | Exercise 2 | Exercise 3 |
|---|---|---|
| `draw_all()`, time for 1000 frames (us) | ⏳ on the board | ⏳ on the board |
| `sizeof(gui::Rectangle)` (bytes) | 24 | 20 |
| `sizeof(gui::Label)` (bytes) | 36 | 32 |
| `sizeof(gui::ProgressBar)` (bytes) | 100 | 84 |

### Checklist

- [x] TODO 1-2 filled in
- [ ] The screen counts down from 100 s and the bar shrinks
- [ ] Table filled in

**How does `Widget<Derived>::draw()` reach `Rectangle::draw_widget()` without `virtual`?
When is the function picked: when the program is built, or when it runs?**

> _Answer:_
> `Widget<Derived>::draw()` does `static_cast<const Derived*>(this)->draw_widget(display)`. `Derived` is
> the template parameter: in `Widget<Rectangle>` this is `static_cast<const Rectangle*>(this)`. The
> cast is safe, because the object really is a `Rectangle` (`Rectangle` derives from
> `Shape<Rectangle>`, which derives from `Widget<Rectangle>`). So the compiler knows the exact class
> and calls `Rectangle::draw_widget()` directly (`bl`, not `blx` through a table), often inlined.
> It is picked when the program is built (compile time). There is no vtable for any `gui` class in the
> `.elf`.

**How many bytes did each class lose? What was in those bytes? Why did `ProgressBar` lose
the most?**

> _Answer:_
> Each class lost its vptr: the 4-byte pointer to the vtable (a pointer is 4 bytes on the RP2040).
> - `Rectangle` 24 -> 20: 4 bytes. Left: `x_`, `y_`, `width_`, `height_` (16) + `filled_` (1) + 3 padding.
> - `Label` 36 -> 32: 4 bytes. Left: `x_`, `y_` (8) + `std::string` (24).
> - `ProgressBar` 100 -> 84: 16 bytes. Its own vptr, and one in each of its three members: `label_`,
>   `border_` and `fill_` are widgets too. 4 vptrs * 4 bytes = 16.
> The vtables themselves (one per class, in Flash) are gone too.

**What is the base class of `Label`? Of `Rectangle`? Can one `std::array` of base class
pointers hold `title`, `bar` and `frame`, like `widgets` in Exercise 1? Why?**

> _Answer:_
> `Label`: `Text<Label>`, which derives from `Widget<Label>`. `Rectangle`: `Shape<Rectangle>`, which
> derives from `Widget<Rectangle>`. `ProgressBar`: `Widget<ProgressBar>`.
> No. `Widget<Label>`, `Widget<Rectangle>` and `Widget<ProgressBar>` are three different classes: each
> template argument makes a new type, and they are not related. There is no common base class, so
> there is no one pointer type for all three. `std::array<const gui::Widget*, 3>` doesn't even
> compile: `Widget` is a template, not a type, it needs `<...>`. Only `draw_all()` can draw them
> together, because it takes each type separately.

**Was CRTP faster? Give one reason to pick `virtual`, and one to pick CRTP.**

> _Answer:_
> Hardly. Both columns draw the same pixels, and the pixels are almost all the time. In the Debug build
> CRTP saves the 3 indirect calls per frame that `draw_all()` still made in Exercise 2; in a Release
> build the compiler already called the functions directly in Exercise 2, so the times are about the
> same. The clear win of CRTP is memory: 4 bytes less per widget object and no vtables.
> Pick `virtual` when the set of objects is only known at run time: one array of `Widget*` with any
> mix, a menu with pages, one `draw()` loop. The code is simpler and makes one function, not one per type.
> Pick CRTP when every type is known when the program is built and RAM or speed counts: no vptr, no
> vtable, direct calls that can be inlined, and mistakes are found by the compiler.

**Attached file(s):**

> _Filename:_ `code/crtp/widget.h`, `code/crtp/progress_bar.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 16 ("Understanding Class Templates",
"Defining Class Templates", "Instantiating a Class Template"). Real-Time C++, Sect. 5.4
("Template Class Types"), pp. 93-94, Sect. 5.7 ("Static Polymorphism"), pp. 97-99, and
Sect. 2.6 ("Reaching the Right Efficiency"), pp. 30-33.*

Exercises 4 and 5 continue in [`homework.md`](homework.md).
