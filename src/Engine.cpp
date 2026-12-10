#include "Engine.h"
#include "Generator.h"
#include "Pipeline.h"
#include "Timer.h"

namespace {

// Runs 'work' and turns any exception into an error message.
template <class F>
string guarded(F&& work) {
    try {
        work();
        return {};
    }
    catch (const invalid_argument& e) { return string("Data error: ") + e.what(); }
    catch (const bad_alloc&)          { return "Out of memory. Try a smaller file or strategy 2."; }
    catch (const exception& e)        { return e.what(); }
    catch (...)                       { return "Unknown error"; }
}

void requireRange(int value, int lo, int hi, const char* what) {
    if (value < lo || value > hi)
        throw out_of_range(string("Invalid ") + what + " option: " + to_string(value));
}

} // namespace

string sd1::process(const wstring& inPath, const wstring& passedPath, const wstring& failedPath,
                    const Options& o, ostream& log, Summary& summary) {
    return guarded([&] {
        requireRange(o.container, 1, 3, "container");
        requireRange(o.strategy, 1, 2, "strategy");
        requireRange(o.impl, 1, 2, "implementation");
        requireRange(o.method, 1, 2, "final grade");
        requireRange(o.sortOrder, 1, 3, "sort order");

        ProcessSummary r = processFile(filesystem::path(inPath), filesystem::path(passedPath),
                                       filesystem::path(failedPath),
                                       static_cast<ContainerKind>(o.container), static_cast<Strategy>(o.strategy),
                                       static_cast<Impl>(o.impl), static_cast<Method>(o.method),
                                       static_cast<SortOrder>(o.sortOrder), log);
        summary.total = r.total;
        summary.passed = r.passed;
        summary.failed = r.failed;
    });
}

string sd1::benchmark(const wstring& inPath, int method, int sortOrder, ostream& log) {
    return guarded([&] {
        requireRange(method, 1, 2, "final grade");
        requireRange(sortOrder, 1, 3, "sort order");
        benchmarkFile(filesystem::path(inPath), static_cast<Method>(method), static_cast<SortOrder>(sortOrder), log);
    });
}

string sd1::generate(const wstring& path, size_t count, ostream& log) {
    return guarded([&] {
        const filesystem::path file(path);
        StudentGenerator gen;
        Timer t;
        gen.generateFile(file, count);
        log << "\nGenerated " << count << " students -> " << pathText(file)
            << "  (" << fixed << setprecision(3) << t.elapsed() << " s)\n" << flush;
    });
}
