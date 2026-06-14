# Production-Quality C++ JavaScript Runtime

A high-performance, lightweight, modern C++20 JavaScript runtime built using the embedded [QuickJS-NG](https://github.com/quickjs-ng/quickjs) engine. Designed for speed, safety (RAII), and detailed debugging capabilities.

---

## Features

- **Modern C++20 Core**: Fully modular design using smart pointers, RAII, and clean separation of concerns.
- **Embedded Engine**: Integrates QuickJS-NG, a modern, highly-compatible community fork of Bellard's original QuickJS engine, ensuring full ES2020 compliance.
- **CLI & Stdin Support**: Run scripts via file path argument or pipe directly through standard input (`stdin`).
- **Complete Console Implementation**: Fully custom `console.log`, `console.warn`, and `console.error` with recursive formatting of objects and arrays.
- **Error Diagnostics**: Complete backtraces for runtime errors and location metrics (line/file) for syntax exceptions.
- **Robust Verification**: Test suite checking standard features, variable declarations (`let`, `const`, `var`), primitives, arrays/string methods, type coercion, and specific algorithmic examples.

---

## Directory Structure

```
cpp-js-runtime/
│
├── CMakeLists.txt              # Top-level CMake configuration
│
├── src/                        # C++ Source Code
│   ├── main.cpp                # CLI entry point and stdin reader
│   │
│   ├── runtime/                # Core JS Engine wrapper
│   │   ├── Runtime.h / .cpp    # RAII JSRuntime and JSContext manager
│   │   └── Executor.h / .cpp   # Script evaluator and error diagnostician
│   │
│   ├── console/                # Standard API implementations
│   │   └── Console.h / .cpp    # Bindings for console.log/warn/error
│   │
│   └── utils/                  # Helper classes
│       ├── FileUtils.h / .cpp  # File and stdin stream reader
│       └── Formatter.h / .cpp  # Recursive JavaScript-to-String formatter
│
├── third_party/
│   └── quickjs/                # Submodule pointing to QuickJS-NG
│
├── examples/                   # JavaScript files demonstrating features
│   ├── odd_even.js             # Basic conditionals and parameters
│   ├── triangle.js             # Nested for-loops
│   ├── armstrong.js            # While-loops, Math object
│   ├── reverse.js              # Array reverse, manual & built-in
│   └── palindrome.js           # String manipulation and regex
│
├── tests/                      # Automated C++ test suites
│   ├── RuntimeTests.cpp        # Tests ES features and API constraints
│   └── ExampleTests.cpp        # Asserts execution of example JS files
│
├── README.md                   # Setup and architecture documentation
└── .gitignore                  # Git patterns to ignore build artifacts
```

---

## Architectural Details

```mermaid
graph TD
    A[main.cpp CLI Entry] -->|Reads Script| B(FileUtils)
    B -->|JS Source String| C[Executor]
    C -->|Evaluates| D[Runtime RAII Wrapper]
    D -->|Initializes| E[QuickJS JSContext]
    D -->|Registers| F[Console Bindings]
    F -->|Formats Output| G(Formatter)
    G -->|Recursively Serializes| H[std::cout / std::cerr]
    C -->|Captures Exceptions| I[Error Diagnostics]
```

### 1. Execution Flow
1. **CLI Intake**: `main.cpp` uses `utils::FileUtils` to read JavaScript code from either a file path argument or standard input.
2. **Context Setup**: The `runtime::Runtime` object initializes the QuickJS environment (`JSRuntime` and `JSContext`) using RAII. It registers the global `console` object and standard bindings.
3. **Compilation & Run**: The `runtime::Executor` invokes `JS_Eval`. QuickJS compiles the source into bytecode and executes it globally.
4. **Console Output**: If the JS code invokes `console`, the C++ callbacks (`js_console_log`, etc.) parse arguments, format them via `utils::Formatter`, and dump them to `stdout` or `stderr`.
5. **Destruction & Cleanup**: When the `Runtime` goes out of scope, all QuickJS references, contexts, and runtimes are safely freed (preventing memory leaks).

### 2. QuickJS Integration
We utilize **QuickJS-NG** inside `third_party/quickjs`. It compiles cleanly as a static library on MSVC, GCC, and Clang. Standard APIs like `Math`, `Date`, array methods (`map`, `filter`, `reduce`), and arrow functions are supported natively by QuickJS-NG out of the box.

### 3. Console Implementation
The `console` object is registered into the global scope. Each method (`log`, `warn`, `error`) calls back to C++ static functions. The `utils::Formatter` recursively inspects the type of JS values (including nested arrays and objects), prints function names, converts date formats, and outputs them cleanly.

### 4. Error Handling Strategy
When `JS_Eval` returns an exception value, `Executor::execute` retrieves the exception object:
- Inspects property fields (`name`, `message`, `stack`, `fileName`, `lineNumber`).
- Outputs structured tracebacks to `stderr`.
- Primitive throws (e.g. `throw 'Error'`) are supported and stringified.

### 5. Performance Optimizations
- **Single Runtime**: A single `JSRuntime` is reused.
- **Reference-Counting RAII**: C++ objects maintain ownership limits to keep memory overhead to a minimum.
- **No Parser Overhead**: Compiles directly to lightweight bytecode inside the engine.
- **Optimized Formatter**: String buffers reserve capacity ahead of time to minimize allocations.

---

## Setup & Compilation Instructions

### Prerequisites
Ensure you have the following installed on your system:
- **CMake** (v3.12 or higher)
- **Compiler supporting C++20**:
  - **Windows**: Visual Studio 2022 (MSVC) or MinGW-w64
  - **macOS**: Xcode Command Line Tools (Clang)
  - **Linux**: GCC (v10+) or Clang (v10+)

---

### Step-by-Step Commands

#### 1. Download and Integrate QuickJS
We clone the QuickJS-NG community fork into the `third_party/quickjs` directory:
```bash
git clone https://github.com/quickjs-ng/quickjs.git third_party/quickjs
```

#### 2. Configure the Project with CMake
Generate build configurations. Use a Release build for compiler optimizations:
```bash
# Create build directory
mkdir build
cd build

# Configure build
cmake -DCMAKE_BUILD_TYPE=Release ..
```

#### 3. Build the Runtime
Compile the executables (main runtime and test binaries):
```bash
cmake --build . --config Release
```
This builds three targets:
- `js_runtime`: The main CLI executable.
- `js_runtime_tests`: General engine capability tests.
- `js_runtime_example_tests`: Verification tests running the JS files in the `examples/` directory.

#### 4. Run Tests
Verify all behaviors are functioning correctly:
```bash
# Run unit tests
./js_runtime_tests

# Run example files verification tests
./js_runtime_example_tests
```

#### 5. Run JavaScript Code
##### A. Execute a JavaScript File
```bash
./js_runtime ../examples/odd_even.js
```

##### B. Pipe JavaScript through Stdin
```bash
# Linux/macOS
echo "console.log('Math.sqrt(256) is:', Math.sqrt(256));" | ./js_runtime

# Windows (PowerShell)
echo "console.log('Math.sqrt(256) is:', Math.sqrt(256));" | ./js_runtime
```
