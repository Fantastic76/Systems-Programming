#pragma once
// Interface between the SD1 engine and the Windows Forms GUI (gui/ folder).
//
// Only plain standard types are used here, so this header can be included from C++/CLI code
// compiled with /clr without pulling in the engine's templates or its "using namespace std".
// Paths are wide strings so that any Windows folder name works; all text written to 'log'
// and every returned error message is UTF-8.
#include <cstddef>
#include <iosfwd>
#include <string>

namespace sd1 {

// The numbers are the same as in the console menu.
struct Options {
    int container = 1;   // 1 vector, 2 list, 3 deque
    int strategy  = 1;   // 1 copy into two new containers, 2 move failed students into one new container
    int impl      = 1;   // 1 hand-written loops, 2 <algorithm> functions
    int method    = 1;   // final grade: 1 average, 2 median
    int sortOrder = 1;   // 1 name, 2 highest final grade first, 3 lowest final grade first
};

struct Summary {
    std::size_t total = 0, passed = 0, failed = 0;
};

// Each function returns an empty string on success, otherwise the error message.
// Exceptions never leave these functions.

// Reads 'inPath', sorts and divides the students and writes the two groups to 'passedPath' and 'failedPath'.
std::string process(const std::wstring& inPath, const std::wstring& passedPath, const std::wstring& failedPath,
                    const Options& options, std::ostream& log, Summary& summary);

// Runs every container x strategy x implementation combination on 'inPath' (no files are written).
std::string benchmark(const std::wstring& inPath, int method, int sortOrder, std::ostream& log);

// Writes a file with 'count' random students.
std::string generate(const std::wstring& path, std::size_t count, std::ostream& log);

} // namespace sd1
