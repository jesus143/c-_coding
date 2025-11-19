## Overview

This folder contains a handful of standalone C++ utilities that surface local
system information. The most featureful program, `api.cpp`, exposes a small HTTP
endpoint (using the single-header [`httplib.h`](https://github.com/yhirose/cpp-httplib))
that returns CPU metadata for the host machine. The remaining sources (`systeminfo.cpp`,
`host_statistics.cpp`, `log_terminal.cpp`, and `test.cpp`) are self-contained
experiments you can compile and run independently.

## Prerequisites

- macOS with Xcode Command Line Tools (for `clang++`) to build the macOS-specific
  utilities (`api.cpp`, `systeminfo.cpp`, `host_statistics.cpp`, `test.cpp`).
  Install with `xcode-select --install` if needed.
- C++17-capable compiler. The instructions below assume `clang++`, but `g++`
  works as well.
- For `log_terminal.cpp`, a Windows compiler that ships `<conio.h>` (MSVC or
  MinGW). This one will not build on macOS out-of-the-box.

All commands below assume your shell is already in the project directory:

```bash
cd /Users/jes/apps/www/c++
```

## Building and Running the HTTP API (`api.cpp`)

1. Ensure `httplib.h` remains next to `api.cpp`. No extra dependencies are
   required because `cpp-httplib` is header-only.
2. Compile and link:

   ```bash
   clang++ api.cpp -std=c++17 -lpthread -o api_server
   ```

   (`-lpthread` is required because `cpp-httplib` spawns worker threads.)

3. Run the service:

   ```bash
   ./api_server
   ```

4. With the server running, hit the endpoint from another terminal:

   ```bash
   curl http://localhost:8080/cpu | jq
   ```

   The JSON payload contains the CPU model string, core count, and a mock CPU
   utilization percentage.

### Troubleshooting

- **Port already in use:** change the port in `svr.listen("0.0.0.0", 8080);`.
- **`httplib.h` not found:** keep the header in the same directory or add
  `-I/path/to/dir` during compilation.
- **Real CPU usage:** `api.cpp` currently returns a random number. For accurate
  readings, port the logic from `host_statistics.cpp` into the API handler.

## System Information Utilities

### `systeminfo.cpp`

Prints CPU brand, logical core count, and macOS version using `sysctl`.

```bash
clang++ systeminfo.cpp -std=c++17 -o systeminfo
./systeminfo
```

### `host_statistics.cpp`

Continuously streams CPU and memory usage using low-level Mach APIs. Link
against IOKit for full compatibility:

```bash
clang++ host_statistics.cpp -std=c++17 -framework IOKit -framework CoreFoundation -o host_statistics
./host_statistics
```

Stop the program with `Ctrl+C`.

### `test.cpp`

Minimal "hello world" used to verify your toolchain.

```bash
clang++ test.cpp -std=c++17 -o test_app
./test_app
```

## Windows-Only Logger (`log_terminal.cpp`)

`log_terminal.cpp` relies on `_getch()` from `<conio.h>`, so it is intended for
Windows. Build it with MSVC inside the Developer Command Prompt:

```cmd
cl /EHsc log_terminal.cpp
log_terminal.exe
```

Each keystroke appears in the console and append to `log.txt` until you press
`Esc`.

## Cleaning Up Build Artifacts

Delete compiled binaries with a simple `rm`:

```bash
rm api_server systeminfo host_statistics test_app
```

(Adjust the filenames if you chose different output names.)

## Next Steps

- Integrate the accurate CPU metrics from `host_statistics.cpp` into the HTTP
  API response.
- Containerize the API for easier distribution (e.g., a small Debian-based
  image with `clang` and `cpp-httplib`).



clang++ -std=c++20 voice_api.cpp -o api
