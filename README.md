# Systems-Programming – Student sorting and grouping

A C++17 console program that reads students (name, surname, 15 homework scores, exam score), calculates the final
grade (average or median), sorts the students and divides them into **passed** (final ≥ 5.0) and **failed**
(final < 5.0). The task of this release is to compare how the program behaves with different **containers**
(`std::vector`, `std::list`, `std::deque`), **division strategies** and **implementations** (hand-written loops vs
`<algorithm>`).

## Releases

| Release | What it contains |
|---|---|
| **v0.25** | Task 2 version. One container type chosen at compile time (`std::deque`, or `std::list` with `-DUSE_LIST`). Students are split by `Classroom::extractFailed`, a single pass that moves failed students out and erases them from the original (one `erase` at the end). Files for 10 000 / 100 000 / 1 000 000 / 10 000 000 students are generated and processed. |
| **v0.3-strategy1** | Container chosen at run time (vector / list / deque). Strategy 1: students are **copied** into two new containers `passed` and `failed`; the original container keeps everything. Added time and memory measurement (`Memory.cpp` counts bytes requested from `operator new`). |
| **v0.3-strategy2** | Same, but Strategy 2: failed students are **moved** into one new container and **erased** from the original, which is then shrunk. Manual version erases one by one; the refactored version uses `std::stable_partition`. |
| **v1.0 (this repository)** | Both strategies in one program with a menu. Every combination of container × strategy × implementation (manual / `<algorithm>`) can be run on one file or benchmarked in a table. Includes `Makefile` (Unix) and `CMakeLists.txt` (any OS). |
| **v1.0 GUI (this repository)** | Windows Forms version of v1.0 (`gui/`, `SD1.exe`): menus, file dialogs, encrypted input files, background processing with a live report, and an installer (`installer/`). The console program is unchanged. |

### `<algorithm>` functions used in v1.0

| Function | Where |
|---|---|
| `std::remove_copy_if` | Strategy 1: one call copies the passed students, one copies the failed ones |
| `std::stable_partition` | Strategy 2: passed students first, failed ones after the split point, order preserved |
| `std::move` (algorithm) + `erase` | Strategy 2: failed tail is moved into the new container, then removed with one `erase` |
| `std::find_if` | `Student`: finds the first invalid homework score |
| `std::sort` / `list::sort` | sorting (list has no random access, so it uses its member `sort`) |
| `std::accumulate` | average of the homework scores |

`std::find`, `std::search`, `std::copy`, `std::remove`, `std::remove_if`, `std::remove_copy`, `std::transform` and
`std::partition` were considered but not needed: `remove_if`/`partition` would either be slower or break the sorted
order of the groups, and the other functions have no step in this program they naturally replace.

## Usage guide

### 1. Requirements
A C++17 compiler (g++ ≥ 7, clang ≥ 5, MSVC 2017+). About 3 GB of free RAM is needed for the 1 000 000 file in
strategy 1, and much more for 10 000 000 students.

### 2. Build with Make (Linux, macOS, WSL)
```bash
git clone <https://github.com/Fantastic76/Systems-Programming.git>
cd <repository-folder>
make            # builds ./studentsort  (objects go to build/)
```
`make run` builds and starts the program, `make clean` removes the build output.

### 3. Build with CMake (any OS)
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```
The executable is `build/studentsort` (Linux/macOS), `build\Release\studentsort.exe` (Visual Studio) or
`build\studentsort.exe` (MinGW/Ninja). Always use a Release build, otherwise the measured times are meaningless.

### 4. Run
Start the program from the folder where the data files should be created (the files are read from and written to the
current directory):
```bash
./studentsort
```
Main menu:

| Choice | Action |
|---|---|
| `1` | Generate `students_10000.txt`, `students_100000.txt`, `students_1000000.txt`, `students_10000000.txt` (do this first; the 10 000 000 file is ~600 MB) |
| `2` | Process one file: choose file → container → strategy → implementation → final grade method → sort order. Writes `passed_<N>.txt` and `failed_<N>.txt` and prints time and memory of every step |
| `3` | Benchmark: choose file (or all four) → grade method → sort order. Runs every container × strategy × implementation and prints a comparison table (no files are written) |
| `0` | Exit |

Typical session: `1` (generate) → `3` → `3` (1 000 000 students) → `1` (average) → `1` (sort by name).

Input file format: a header line, then one student per line: `Name Surname hw1 … hw15 exam`, scores 0–10.

## Windows Forms version (SD1 v1.0 GUI)

`SD1.exe` is a Windows Forms front end for the same C++ engine. The forms are written in C++/CLI
(.NET Framework 4.8); the engine files in `src/` are compiled as ordinary native C++17 and called
through `include/Engine.h`, so the console and the GUI produce the same results.

### Where each requirement is met

| Requirement | Where in SD1.exe |
|---|---|
| Graphical user interface for SD1 v1.0 | `gui/MainForm.h` (window layout, Windows Form Designer format) and `gui/MainForm.cpp` (event handlers) |
| Menu for saving data in the program to a file | **File > Save displayed data as...** (Ctrl+S): `SaveFileDialog`, saves the text of the selected tab (input data, results or report) |
| Menu for reading from a file and choosing the result file | **File > Open student file...** (Ctrl+O): `OpenFileDialog`. **File > Choose result file...** (Ctrl+R): `SaveFileDialog`; the passed and failed students are written to `<name>_passed.txt` and `<name>_failed.txt` next to it |
| Menu about the program and its closure | **Help > About SD1...** (F1) and **File > Exit** (Alt+F4) |
| Key input in the menu when input files are encrypted and decrypted | **Key > Enter key...** (Ctrl+K), **Clear key**, **Encrypt a file...**, **Decrypt a file...**. An encrypted student file (`*.enc`) opened with File > Open is decrypted with the key before processing |
| TextBox for reading and displaying data | Three multi-line `TextBox` tabs: **Input data** (the opened file), **Results** (passed and failed students), **Report** (times, memory, benchmark tables, written live while the engine runs) |
| `OpenFileDialog()` and `SaveFileDialog()` | `openFileDialog` and `saveFileDialog` components of `MainForm`, used by every file command |
| Installer; creator and `C:\Program Files\VVK\Pablo_Del_Cano\*.exe` | `installer/SD1Setup.iss`: publisher **VVK**, author **Pablo Del Caño**, installs `SD1.exe` to `C:\Program Files\VVK\Pablo_Del_Cano\` |

Other menu items: **File > Generate test file...** (random student files of any size, 10 000 to 10 000 000
presets), **Run > Process file** (F5) and **Run > Benchmark all combinations** (F6). Settings (container,
strategy, implementation, final grade, sort order) are chosen in the Settings box. Long jobs run on a
background thread, so the window stays responsive; a student file can also be dragged into the window.

### Building SD1.exe

1. Visual Studio 2022 (or newer) with the **Desktop development with C++** workload. In the Visual Studio
   Installer, under *Individual components*, also tick **C++/CLI support for v143 build tools (Latest)**
   (or the C++/CLI component of your toolset version) and **.NET Framework 4.8 targeting pack**.
2. Open `SD1.sln`, choose **Release | x64** and build (Ctrl+Shift+B).
3. The program is `bin\x64\Release\SD1.exe`. The Release build also copies the Visual C++ runtime DLLs next
   to it, so the installed program runs on PCs without the Visual C++ Redistributable.

The forms can be opened in the Form Designer (double-click `MainForm.h`, `KeyForm.h` or `GenerateForm.h`).

If the build stops with *"C++/CLI support is not installed"* or *MSB3644 (.NET Framework 4.8 reference
assemblies not found)*, add the two components from step 1. If the linker ever reports `LNK2005` for
`operator new`, add `SD1_NO_HEAP_TRACKING` to *C/C++ > Preprocessor > Preprocessor Definitions* of
`Memory.cpp` (the program then works the same, only the memory columns of the report show 0).

### Building the installer

1. Install [Inno Setup](https://jrsoftware.org/isdl.php) 6.3 or newer.
2. Double-click `installer\build-installer.cmd` (builds SD1.exe and the installer), or build SD1.exe in
   Visual Studio and open `installer\SD1Setup.iss` in the Inno Setup Compiler and press Ctrl+F9.
3. The result is `installer\Output\SD1_Setup_1.0.exe`. It installs to `C:\Program Files\VVK\Pablo_Del_Cano\`,
   adds a Start menu shortcut (VVK > SD1), an optional desktop shortcut and an uninstaller, and shows
   VVK as publisher in *Settings > Apps > Installed apps*. It checks that .NET Framework 4.8 is present.

If a Visual Studio *Setup Project* is required instead, install the **Microsoft Visual Studio Installer
Projects 2022** extension, add a *Setup Project* to the solution and set: `Author` = Pablo Del Caño,
`Manufacturer` = VVK, `ProductName` = SD1, `Version` = 1.0, `TargetPlatform` = x64; in *File System >
Application Folder* set `DefaultLocation` = `[ProgramFiles64Folder][Manufacturer]\Pablo_Del_Cano`; add
*Project Output > Primary output* of SD1 and the `*.dll` files from `bin\x64\Release`, plus a shortcut.

### Encrypted student files

**Key > Encrypt a file...** turns a student file into an `.enc` file: the key is stretched with
PBKDF2-HMAC-SHA256 (100 000 iterations, random salt), the data is encrypted with AES-256-CBC and the file is
protected by an HMAC-SHA256, so a wrong key or a modified file is reported before anything is decrypted. The
key is kept in memory only. Opening an `.enc` file asks for the key, decrypts it to a temporary file (deleted
afterwards) and processes it like any other file; the result files are written as plain text.

### Engine changes for the GUI

* `processFile` / `benchmarkFile` take file paths and write their log to any `std::ostream` (the console
  version still passes `students_<N>.txt` and `std::cout`, so its behaviour is unchanged).
* `include/Engine.h` + `src/Engine.cpp`: a small interface with only standard types (wide-string paths,
  UTF-8 messages) that the C++/CLI code calls; exceptions are turned into error messages there.
* `Memory.cpp`: the allocation counters are `std::atomic`, because the GUI runs the engine on a
  background thread.
* File paths are `std::filesystem::path`, so folders with non-ASCII names (e.g. `D:\Estudios\Año 2`) work.

## Results

Measured on one core, g++ 13 `-O2`, final grade = average, sorted by name, one run each (expect some noise).
Divide time in seconds; "left" = extra memory still allocated after the division.

| n | container | S1 manual | S1 algorithm | S2 manual | S2 algorithm |
|---|---|---|---|---|---|
| 100 000 | vector | 0.0167 | 0.0142 | 17.41 | 0.0088 |
| 100 000 | list | 0.0123 | 0.0153 | **0.0052** | 0.0245 |
| 100 000 | deque | 0.0067 | 0.0107 | 8.16 | 0.0054 |
| 1 000 000 | vector | 0.188 | 0.203 | skipped | 0.192 |
| 1 000 000 | list | 0.185 | 0.344 | 0.126 | 0.502 |
| 1 000 000 | deque | **0.087** | 0.120 | skipped | 0.124 |

Memory at 1 000 000 students: strategy 1 leaves +168 MB (deque) … +225 MB (vector) allocated; strategy 2 leaves
0 MB (list), 1.2 MB (deque), 11.7 MB (vector).
The 10 000 000 file was not benchmarked (not enough RAM on the test machine).

### Comments

* **Strategy 1 is memory-inefficient – confirmed.** Every student exists twice afterwards, so the extra memory is
  about as large as the original container (≈ 170–225 MB at 1 000 000 students). Strategy 2 leaves almost nothing.
* **Strategy 1: `deque` is the fastest container** (about 2× faster than vector and list). Copying only needs
  `push_back`; deque grows in blocks without moving old elements and keeps good cache locality, vector has to
  reallocate and move, list allocates one node per student.
* **Strategy 2 with one-by-one erasing is "painful" for vector and deque:** every `erase` shifts the rest of the
  container, O(n²) overall – 17.4 s (vector) and 8.2 s (deque) already for 100 000 students, so these runs are
  skipped above 100 000. `list` erases in O(1) and is by far the best container for this naive version.
* **The algorithm version fixes it:** `stable_partition` + one `erase` makes vector and deque
  roughly 1000–2000× faster at 100 000 students (17.4 s → 0.009 s, 8.2 s → 0.005 s) and the result keeps the order.
* **For `list`, algorithms are slower than hand-written code** (S2: 0.126 s manual vs 0.50 s algorithm). A list can
  unlink nodes without moving any data, but `stable_partition` and `remove_copy_if` work through element moves/copies
  and temporary buffers. The same reason explains why `remove_copy_if` is slower for list in strategy 1 (the predicate
  also runs twice per student).
* **Overall:** the fastest combination for the whole task is strategy 2 on `list` (manual erase) or on `deque` with
  `stable_partition`; the best strategy-1 result is `deque`. When memory matters, strategy 2 wins either way.
  Sorting is a separate cost: `list` sorts fastest (0.16 s for 1 000 000), vector 0.42 s, deque 0.85 s.

## Project structure
```
src/              .cpp files (main, Pipeline, Student, Generator, Input, Memory, Engine)
include/          .h files (Classroom.h = container/strategy logic, Engine.h = interface for the GUI, ...)
gui/              Windows Forms version (C++/CLI): MainForm, KeyForm, GenerateForm, FileCrypto, SD1.vcxproj
installer/        Inno Setup script and build script for SD1_Setup_1.0.exe
SD1.sln           Visual Studio solution for the Windows Forms version
Makefile          Unix build of the console version
CMakeLists.txt    cross-platform build of the console version
```

## License
See `LICENSE`.
