# Exercise Session 7

Work through the exercises in order. Write answers in the `_Answer:_` blocks. Commit this
file and your `.cpp` files. Do **not** commit your Wi-Fi password (see Exercises 1 and 2).

Exercises 1-3 are for the session. Exercises 4 and 5 are homework.
See [`homework.md`](homework.md).

---

## Exercise 1: Cat facts over Wi-Fi

**Goal:** Join your hotspot and fetch a cat fact from the internet over HTTPS.

`cyw43_arch_...` functions drive the Wi-Fi chip. `cyw43_arch_enable_sta_mode()` lets the
Pico join a network: station mode (STA). In Exercise 2 it makes its own: access point (AP).

The starter fetches one fact each time you press the PicoBricks button.
You look at the request it sends and the response it gets.

This exercise uses the internet. The Pico W joins a network like a phone does. The
classroom network needs a login page, which the Pico can't fill in. So use the **hotspot
on your phone**:

- Set it to **2.4 GHz**. The Pico W can't use 5 GHz. On an iPhone, turn on **Maximize Compatibility**.
- Use **WPA2** security, not WPA3 only.

### Instructions

1. Create a project `catfact`. Copy all files from [`code/catfact/`](code/catfact/) into
   it.
2. In `CMakeLists.txt`, find `target_link_libraries(catfact ...)` with `pico_stdlib`.
   Remove any `pico_cyw43_arch_...` library the generator added. Then add these lines
   below it:

   ```cmake
   target_link_libraries(catfact
           pico_cyw43_arch_lwip_threadsafe_background
           pico_lwip_http
           pico_lwip_mbedtls
           pico_mbedtls
   )
   include(${CMAKE_CURRENT_LIST_DIR}/wifi.cmake)
   target_compile_definitions(catfact PRIVATE
           WIFI_SSID="${WIFI_SSID}"
           WIFI_PASSWORD="${WIFI_PASSWORD}"
   )
   ```

   Make a new file `wifi.cmake` next to `CMakeLists.txt`. Use your own hotspot name and
   password:

   ```cmake
   set(WIFI_SSID "your hotspot name")
   set(WIFI_PASSWORD "your password")
   ```

   The `.gitignore` in the repository lists `wifi.cmake`, so Git skips it. Run
   `git status`: `wifi.cmake` must not show up. If it does, add the line `wifi.cmake` to
   `.gitignore`.

   Add `example_http_client_util.c` to `add_executable(catfact ...)`. Build once. It takes
   a while: mbedTLS is big.
3. Read `main()`. Find where the Pico joins the hotspot, where it fills in `request`, and
   where it checks `result`.
4. Read `on_body()`. lwIP calls it once for each piece of the response. It adds the piece
   to `body`.
5. Turn on the hotspot. Open the Serial Monitor, build and run. Press the button. Each
   press prints a new fact.
6. Change `URL` to `"/nothing"`. Build, run and press the button. Read the output. Then
   put `"/fact"` back.
7. Remove the `extern "C" { }` around the `#include`. Build and read the error. Then put
   it back.

### Checklist

- [ ] A new cat fact on each button press
- [ ] Output for `/nothing` read (step 6)
- [x] Hotspot name and password only in `wifi.cmake`; `git status` does not list it
- [x] `extern "C"` error read (step 7)

**What does `request` hold before it is sent? Which function gets the response, and where
does the response end up?**

> _Answer:_
> Before it is sent, `request` holds everything needed for one HTTPS GET: the host name
> (`catfact.ninja`), the path (`/fact`), the function to call with the response (`recv_fn =
> on_body`), the argument for that function (`callback_arg = &body`) and the TLS configuration
> (which also makes the port 443). Everything else is zero, because of `request {}`.
> `on_body()` gets the response. lwIP calls it once for each piece that arrives, so it can run
> several times for one response. It casts `arg` back to `std::string*` and adds the bytes to
> it, so the response body ends up in the local variable `body` in `main()`.

**What is the `Body:` line? Which part does `extract_fact()` pick out, and how?**

> _Answer:_
> The `Body:` line is the whole body of the HTTP response: JSON text like
> `{"fact":"...","length":...}`. The status line and the headers are not in it. (Sometimes the
> server sends the body in pieces. Then the length of each piece is in the text too.)
> `extract_fact()` picks out only the text of the `"fact"` value. `find()` looks for
> `"fact":"`, the text starts right after that key, a second `find()` looks for the next `"`,
> and `substr(from, end - from)` copies what is in between. If the key is missing, `find()`
> gives `std::string::npos` and the function returns `(no fact in: ...)`. Weakness: a `\"`
> inside the fact would cut the text off too early.

**What did step 6 print? What is `result` then? Where does the server say that something
went wrong?**

> _Answer:_
> With `/nothing` the program prints no `Request failed`. It prints `Body:` with the server's
> error text instead of a fact, then `Fact 1: (no fact in: ...)` with that same text, because
> `extract_fact()` finds no `"fact"` key in it.
> `result` is still 0 (`HTTPC_RESULT_OK`). `result` only says that the transfer worked:
> connected, request sent, complete response received. The server says that something went
> wrong in the HTTP status code, in the first line of the response: `404 Not Found`. 4xx means
> the client made the mistake, here a path that does not exist. The program never looks at the
> status code. To see it, set `request.result_fn` and read its `srv_res` parameter.

**What is the difference between station mode (STA) and access point mode (AP)? Which
mode is your phone in while it runs the hotspot?**

> _Answer:_
> STA: the device joins a network that already exists, with its name and password, and gets an
> IP address from it. AP: the device makes the network, and others join it. The phone is the
> access point while it runs the hotspot, and the Pico is the station. (Towards the mobile
> network the phone is a client, which is where the internet comes from.)

**What was the error in step 7? Is it from the compiler or the linker? Why?**

> _Answer:_
> ``undefined reference to `http_client_request_sync(async_context*,
> EXAMPLE_HTTP_REQUEST*)'``, then `collect2: error: ld returned 1 exit status`.
> It is from the linker (`ld`). The compiler is happy: the header declares the function, so
> the call is valid. But without `extern "C"` the C++ compiler thinks it is a C++ function and
> mangles the name (adds the parameter types to it). `example_http_client_util.c` is compiled
> as C, so its symbol is plain `http_client_request_sync`. The two names don't match, so the
> linker can't find the function. `extern "C"` tells C++ to use the plain C name.

**The TLS configuration gets no certificate (`nullptr, 0`). The data is encrypted. Can
you be sure you talk to the real catfact.ninja?**

> _Answer:_
> No. TLS gives encryption, integrity and server authentication, but authentication needs a
> trusted (CA) certificate to check the server's certificate against. With `nullptr, 0` the
> Pico has none, so it accepts any certificate. Someone in between (a fake hotspot or a false
> DNS answer) could pretend to be catfact.ninja. The connection would still be encrypted, but
> to the wrong server. Fine for cat facts, not for passwords or control commands.

**Why are the hotspot name and password in `wifi.cmake`, not in `catfact.cpp` or
`CMakeLists.txt`? What happens if you delete `wifi.cmake` and build?**

> _Answer:_
> `catfact.cpp` and `CMakeLists.txt` are committed and pushed, so a password in them would be
> visible to everyone with access, and it stays in the Git history even if it is deleted
> later. `wifi.cmake` is in `.gitignore`, so it stays on my PC. CMake reads it and passes the
> values to the compiler as macros (`WIFI_SSID`, `WIFI_PASSWORD`).
> Without `wifi.cmake` the build stops in CMake, before anything is compiled: `CMake Error ...
> include could not find requested file: .../wifi.cmake`. The password is still in the
> finished program (`.uf2`), so that file should not be shared either.

**Attached file(s):**

> _Filename:_ `code/catfact/catfact.cpp`, `code/CMakeLists.txt`

*Read more (optional): Real-Time C++, Sect. 6.6 ("Understand Name Mangling and
De-mangling"), pp. 121-123: why C++ names don't match C names. Beginning C++17,
Chapter 7 ("Searching Strings", "Accessing Substrings"): `find()` and `substr()` used in
`extract_fact()`.*

---

## Exercise 2: A web server on the Pico

**Goal:** Show the Pico's status in the browser and switch the red LED from there.

Now the Pico is the server. The starter has a class for it, `HTTPServer`, in
`Connection.h` and `Connection.cpp`. It uses lwIP's web server, **httpd**. The page is
`content/index.shtml`. CMake builds it into flash.

- **SSI**: the server replaces a tag like `<!--#uptime-->` with text from your function.
  Tags are at most 8 characters.
- **CGI**: a path like `/led/on` calls your function. It returns the page to send.

The starter writes each handler as a lambda: `[]() -> std::string { return "ON"; }`.

The Pico makes its own network here (AP), so no phone is needed. Your PC joins it and has
no internet meanwhile. Pick a unique name: if a network nearby already has it, the Pico
stops.

### Instructions

1. Create a project `webserver`. Copy all files and the `content` folder from
   [`code/webserver/`](code/webserver/) into it. `webserver.cpp` replaces the generated one.
   Create a new `wifi.cmake` next to `CMakeLists.txt`, with a name for the Pico's network:

   ```cmake
   set(AP_SSID "a unique name")
   set(AP_PASSWORD "8 characters or more")
   ```
2. In `CMakeLists.txt`, add `Connection.cpp` to `add_executable(webserver ...)`. Remove any
   `pico_cyw43_arch_...` library, like in Exercise 1. Then add below `target_link_libraries`:

   ```cmake
   target_link_libraries(webserver
           pico_cyw43_arch_lwip_threadsafe_background
           pico_lwip_http
           pico_lwip_mdns
           pico_httpd_content
           hardware_adc
   )
   pico_add_library(pico_httpd_content NOFLAG)
   pico_set_lwip_httpd_content(pico_httpd_content INTERFACE
           ${CMAKE_CURRENT_LIST_DIR}/content/404.html
           ${CMAKE_CURRENT_LIST_DIR}/content/index.shtml
   )
   include(${CMAKE_CURRENT_LIST_DIR}/wifi.cmake)
   target_compile_definitions(webserver PRIVATE
           AP_SSID="${AP_SSID}"
           AP_PASSWORD="${AP_PASSWORD}"
   )
   target_sources(webserver PRIVATE
           ${PICO_SDK_PATH}/lib/btstack/3rd-party/lwip/dhcp-server/dhserver.c
   )
   target_include_directories(webserver PRIVATE
           ${PICO_SDK_PATH}/lib/btstack/3rd-party/lwip/dhcp-server
   )
   ```

   `dhserver.c` is a small DHCP server from the SDK. It gives your PC its address.
3. Open the Serial Monitor **before** you run. Build and run. Join the Pico's network with
   your PC. Open the address from the `Open in your browser:` box. Temperature shows
   `***UNKNOWN TAG temp***`.
4. Fill in TODO 1. Copy the `"button"` SSI and change it. Use `read_temperature()`.
   `std::to_string()` turns a number into text.
5. Fill in TODO 2. Copy the `"/led/on"` CGI and change it. `gpio_put()` switches the LED.
6. Build and run. Hold the button and press F5 to reload the page. Then click **LED on**
   and **LED off**.

### Checklist

- [ ] The page opens on your PC
- [ ] TODO 1 and 2 filled in; the page shows the temperature
- [ ] **LED on** and **LED off** switch the red LED

**Find `<!--#uptime-->` in `index.shtml`. Which function makes its text? When does it
run? Why does the number change only when you reload?**

> _Answer:_
> The lambda given to `HTTPServer::AddSSIHandler({"uptime", ...})` in `webserver.cpp`. It
> takes the time since the hotspot started, in seconds, and returns it with
> `std::to_string()`.
> It is only registered at start-up. It runs each time the server sends `index.shtml` and
> reaches the tag, so once per request. The browser gets finished text, with the number
> already in it, and nothing in the page asks again. HTTP is request/response: the server
> can't push a new number by itself. A reload is a new GET, so the lambda runs again.

**Set `AP_SSID` to the name of a network near you, like your phone's hotspot. Build and
run. What does the Pico print? Put your own name back.**

> _Answer:_
> `HTTP Server Error: A WiFi called <name> is already around. Pick a unique AP_SSID in
> wifi.cmake`, then `HTTP Server Error: Hotspot not started. Exiting with -1`.
> The Pico scans for networks first (in station mode) and stops if one has the same name.
> `Init()` returns -1, so there is no hotspot and no web server. `main()` ignores the return
> value and just keeps looping.

**Click LED on, then LED off. Use the back button once and press F5. What does the
browser ask for, and what happens to the LED? A REST API would not change the LED on a
GET. Why is that a good rule?**

> _Answer:_
> The back button goes back to the address `/led/on`. Going back can show a saved copy of the
> page, or already ask the server again: the browser decides. F5 always sends `GET /led/on`
> again, so the LED switches on, although I only wanted to reload the page.
> A GET should only read. Browsers repeat GETs whenever they like (reload, back, preloading
> links, crawlers), so a GET that changes something can run again without anyone meaning to.
> If GET never changes state, repeating it is always safe. REST would use `GET /api/led` to
> read and `PUT /api/led` with `{"state": true}` to change it.

**Attached file(s):**

> _Filename:_ `code/webserver/webserver.cpp`, `code/CMakeLists.txt`

*Read more (optional): Beginning C++17, Chapter 18 ("Lambda Expressions", "The
std::function<> Template"): the handlers in `HTTPServer`. Real-Time C++, Sect. 6.18 ("Use
Lambda Expressions"), pp. 139-140.*

---

## Exercise 3: A Fraction class with operators

**Goal:** Give a `Fraction` class the operators `+=`, `+`, `*` and `==`.

`a + b` calls `a.operator+(b)`. The starter has `Fraction& operator+=(const Fraction& other)`:
it changes `*this` and returns it. Below the class, the starter has a non-member
`operator-` as an example. You write:

- `Fraction operator+(const Fraction& other) const`: a member. Returns a new `Fraction`.
- `Fraction operator*(int factor, const Fraction& fraction)`: a non-member, for an `int`
  on the left.

The starter keeps every `Fraction` reduced with `std::gcd()`: `2/4` becomes `1/2`. A sum
`a/b + c/d` is `(a*d + c*b) / (b*d)`.

### Instructions

1. Create a project `fraction`. Copy in [`code/fraction.cpp`](code/fraction.cpp).
2. Read the class. Find the constructor, `reduce()` and `print()`.
3. Read `operator+=`. It changes `numerator_` and `denominator_`, then calls `reduce()`.
4. Fill in TODO 1. `a + b` must not change `a`, so work on a copy:
   `Fraction result {*this};`. Add `other` to `result` with `+=`. Return `result`.
5. Fill in TODO 2. `operator*` builds a new `Fraction`.
6. Fill in TODO 3. `operator==` compares both members.
7. Read the non-member `operator-` below the class. Fill in TODO 4 the same way: a
   non-member `operator*`. Use the member one.
8. Fill in TODO 5. Open the Serial Monitor, build and run. Fill in the table.
9. Comment out your non-member `operator*`. Build and read the error. Put it back.
10. Add the line `show("half + 1 = ", half + 1);`. Build and read the error. Remove it.

| Line | Your output |
|---|---|
| `half + third` | 5/6 |
| `half * 3` | 3/2 |
| `3 * half` | 3/2 |
| `sum` | 1/1 |
| `sum == 1/1` | yes |

### Checklist

- [x] TODO 1-5 filled in; the table filled in
- [x] `operator+` uses `operator+=`
- [x] Errors read (steps 9 and 10)

**Why does `operator+=` return `Fraction&`, but `operator+` returns `Fraction`?**

> _Answer:_
> `a += b` changes `a`, and `a` still exists after the call, so it can return a reference to
> it (`*this`): no copy, and `(a += b) += c` keeps working on `a`.
> `a + b` must not change `a`. The sum is a new object, `result`, local to the function. It is
> destroyed when the function returns, so a reference to it would dangle. It has to be
> returned by value.

**What was the error in step 9? Why can't `3 * half` use a member function?**

> _Answer:_
> `error: no match for 'operator*' (operand types are 'int' and 'const Fraction')`.
> A member operator is called on its left operand: `half * 3` is `half.operator*(3)`. In `3 *
> half` the left operand is an `int`. An `int` is not a class and has no member functions, so
> `3.operator*(half)` can't exist. A non-member gets both operands as parameters,
> `operator*(3, half)`, so the `int` can be on the left.

**What was the error in step 10? Which operator would make `half + 1` work?**

> _Answer:_
> `error: no match for 'operator+' (operand types are 'const Fraction' and 'int')`, with the
> note `no known conversion for argument 1 from 'int' to 'const Fraction&'`.
> `Fraction operator+(int number) const` would make it work, as a member: `return *this +
> Fraction {number, 1};`. (Or a constructor `Fraction(int)` without `explicit`: then the
> compiler turns `1` into `1/1` by itself and uses the `operator+` that is already there.)

**`sum` is `1/3 + 1/3 + 1/3`. What would `sum == Fraction {1, 1}` give without
`reduce()`? Why?**

> _Answer:_
> `false` ("no"). Without `reduce()`, `sum` goes 0/1, 1/3, 6/9, 27/27. `operator==` compares
> the members: 27 == 1 is false, although 27/27 and 1/1 are the same number. It only works
> because every `Fraction` is stored reduced, so each number has exactly one form. Without
> `reduce()`, `==` would have to cross-multiply: `a * d == c * b`.

**Attached file(s):**

> _Filename:_ `code/fraction.cpp`

*Read more (optional): Beginning C++17, Chapter 12 ("Implementing an Overloaded
Operator", "Nonmember Operator Functions", "Implementing One Operator in Terms of
Another", "Member vs. Nonmember Functions"). Real-Time C++, Sect. 13.2 ("A Scalable
Fixed-Point Template Class"), pp. 270-273: the operators a number class should have.*

Exercises 4 and 5 continue in [`homework.md`](homework.md).
