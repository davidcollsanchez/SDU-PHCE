# Exercise Session 4, Homework

Do these after Exercises 1-3 (in [`instructions.md`](instructions.md)). Write your
answers directly in this file, in the `_Answer:_` blocks under each question, and commit
it to your own copy of the repository.

---

## Exercise 4: Raw pointers and smart pointers

**Goal:** Free memory yourself with a raw pointer, then let a smart pointer do it for you.

### Instructions

1. Create a project `smart_pointers` and copy in this program:

   ```cpp
   #include <iostream>
   #include <memory>

   #include "pico/stdlib.h"

   int main()
   {
       stdio_init_all();

       // Part 1: a raw pointer. You asked for the memory with new, so you must give it back.
       int* raw {new int {42}};
       std::cout << "*raw = " << *raw << std::endl;

       // TODO 1: give the memory back with delete, then set raw to nullptr.

       std::cout << "raw is " << (raw ? "still set" : "nullptr") << std::endl;

       // Part 2: a smart pointer. It frees its memory by itself, so there is no delete.
       std::unique_ptr<int> first {std::make_unique<int>(42)};
       std::unique_ptr<int> second {nullptr};

       // TODO 2: move the int from first to second: second = std::move(first);

       std::cout << "first is " << (first ? "full" : "empty")
                 << ", second is " << (second ? "full" : "empty") << std::endl;

       while (true)
       {
           sleep_ms(1000);
       }
   }
   ```
2. Fill in both TODOs. Open the Serial Monitor, then build and run. You got it right if
   you see exactly this:

   ```
   *raw = 42
   raw is nullptr
   first is empty, second is full
   ```
3. Replace your TODO 2 line with `second = first;` and build. Read the error, then put
   your line back.
4. Now crash it on purpose: forget the `delete`. Replace the `while (true)` loop at the
   end with this one, build and run:

   ```cpp
   int leaked_kb {0};
   while (true)
   {
       int* leak {new int[256]};  // 1 KB, and no delete[]
       ++leaked_kb;
       std::cout << "leaked " << leaked_kb << " KB, last one at " << leak << std::endl;
   }
   ```
   It stops with `*** PANIC *** Out of memory`. Your board is fine, just re-flash it.

### Checklist

- [x] Output matches step 2
- [x] Error from `second = first;` read
- [x] Out of memory panic seen

**Part 2 has no `delete`. When is the memory that `second` owns freed?**

> _Answer:_ When `second` is destroyed: the `unique_ptr`'s destructor calls `delete` on the
> int it owns. That happens automatically when `second` goes out of scope (here at the end
> of `main()`), or earlier if it is reset or assigned another pointer. This is RAII: the
> object's lifetime controls the resource. (In this program `main()` never returns because
> of the infinite loop, so in practice the int lives until the board is reset. It is
> still not a leak, because something owns it and will free it.) `first` frees nothing,
> because after the move it is empty (`nullptr`).

**Why won't `second = first;` compile? What does the "unique" in `unique_ptr` mean?**

> _Answer:_ The compiler reports that the copy assignment operator of `std::unique_ptr` is a
> deleted function (`use of deleted function ... unique_ptr& operator=(const unique_ptr&) =
> delete`). "Unique" means exactly **one** owner at a time. A copy would give two
> `unique_ptr`s owning the same int, and both destructors would `delete` it: a double free.
> So copying is forbidden and ownership can only be **moved** with `std::move`, which
> transfers the pointer to `second` and leaves `first` as `nullptr`.

**How many KB leaked before the panic in step 4? The chip has 264 KB of RAM, so why not
264?**

> _Answer:_ It leaked **235 KB** before `*** PANIC *** Out of memory`. The heap is only
> the part of RAM that nothing else uses:
> - The 264 KB are 256 KB of main SRAM (`0x20000000`–`0x2003FFFF`) plus two 4 KB scratch
>   banks (`0x20040000`–`0x20041FFF`), which hold the stacks of core 0 and core 1. The
>   heap can't grow into them.
> - The first ~18.7 KB of main SRAM hold the global and static variables (`.data`/`.bss`,
>   including SDK and stdio buffers) and code the SDK copies into RAM, so the first block
>   was at `0x20004ab8`, not at `0x20000000`.
> - Every `new int[256]` costs more than 1 KB: the addresses go up by `0x408` = 1032 bytes
>   each time, i.e. 1024 bytes of data plus 8 bytes of bookkeeping the allocator stores
>   next to each block.
>
> The last block started at `0x2003fa08` and ended at `0x2003fe10`. The next one would
> have crossed the end of the heap at `0x20040000`, so `new` failed and the SDK panicked.

---

## Exercise 5: Pointers vs. references

**Goal:** Change a variable in `main()` from inside a function. The LED shows whether
it worked.

### Instructions

1. Create a project `references`, with the LED on GPIO 7 as in Exercise 1, and copy in
   this program:

   ```cpp
   #include <iostream>

   #include "hardware/gpio.h"
   #include "pico/stdlib.h"

   constexpr uint LED_PIN {7};

   void toggle_by_value(bool led_on)  // gets a copy
   {
       led_on = !led_on;
   }

   void toggle_by_pointer(bool* led_on)  // gets the address
   {
       // TODO 1: flip the bool that led_on points at.
   }

   void toggle_by_reference(bool& led_on)  // gets another name for the same bool
   {
       // TODO 2: flip the bool.
   }

   int main()
   {
       stdio_init_all();
       gpio_init(LED_PIN);
       gpio_set_dir(LED_PIN, GPIO_OUT);

       bool led_on {false};

       while (true)
       {
           toggle_by_value(led_on);  // the line you change in steps 3 and 4

           gpio_put(LED_PIN, led_on);
           std::cout << "led_on is " << (led_on ? "ON" : "OFF") << std::endl;
           sleep_ms(500);
       }
   }
   ```
2. Build and run it as it is. The LED stays off.
3. Fill in TODO 1 and change the call to `toggle_by_pointer(&led_on);`. The LED blinks.
4. Fill in TODO 2 and change the call to `toggle_by_reference(led_on);`. The LED blinks.

### Checklist

- [x] By value: LED stays off
- [x] By pointer: LED blinks
- [x] By reference: LED blinks

**Why does the LED stay off with `toggle_by_value()`?**

> _Answer:_ Pass by value copies the argument. The parameter `led_on` inside
> `toggle_by_value()` is a separate local bool in the function's stack frame that starts
> with the same value. The function flips only that copy, and the copy is destroyed when
> the function returns. `main()`'s `led_on` is never touched, so it stays `false` and the
> LED stays off.

**A pointer can be `nullptr`, a reference can't. Which of the two would you use for this
function, and why?**

> _Answer:_ A reference (`bool&`). The function always needs exactly one bool to flip, and
> "no bool" is never a valid input. A reference can't be `nullptr` and can't be reseated,
> so the function needs no null check, the body is simpler (`led_on = !led_on` instead of
> `*led_on = !*led_on`) and the call is simpler (`led_on` instead of `&led_on`). With a
> pointer, a `nullptr` argument would make `*led_on` undefined behaviour (a crash) unless
> I added a check. A pointer only makes sense when "no object" is a meaningful option,
> or when a C API requires one (like the SDK's `void* user_data` in Exercise 2).

---

*Read more (optional): Beginning C++17, Chapter 6 ("Dynamic Memory Allocation", "Raw
Pointers and Smart Pointers") and Chapter 8 ("References vs. Pointers").*
