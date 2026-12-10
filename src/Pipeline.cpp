#include "Pipeline.h"
#include "Generator.h"
#include "Timer.h"
#include "Memory.h"

namespace {

const double MB = 1024.0 * 1024.0;

// The naive "erase one by one" strategy 2 is O(n^2) for vector and deque; above this size
// the benchmark skips it instead of running for hours.
const size_t NAIVE_ERASE_LIMIT = 100000;

const char* name(ContainerKind k) {
    return k == ContainerKind::Vector ? "vector" : k == ContainerKind::List ? "list" : "deque";
}
const char* name(Strategy s) { return s == Strategy::CopyToTwo ? "1 (copy to 2)" : "2 (move to 1)"; }
const char* name(Impl i)     { return i == Impl::Manual ? "manual" : "algorithm"; }

struct Result {
    double seconds = 0;
    double peakExtraMB = 0;    // highest extra heap use during the division
    double liveExtraMB = 0;    // extra heap use that remains after the division
    size_t passed = 0, failed = 0;
};

// Divides 'room' with the given strategy and measures time and memory. Strategy 1 leaves
// 'room' untouched; strategy 2 leaves only the passed students in it. If 'keep' is not null,
// the two resulting groups are handed back (for writing to files).
template <class C>
Result divide(Classroom<C>& room, Strategy st, Impl impl, Method m,
              Classroom<C>* keepPassed = nullptr, Classroom<C>* keepFailed = nullptr) {
    Result r;
    const size_t base = memtrack::current();
    memtrack::resetPeak();
    Timer t;

    if (st == Strategy::CopyToTwo) {
        auto groups = room.splitCopy(m, impl);
        r.seconds = t.elapsed();
        r.peakExtraMB = (memtrack::peak() - base) / MB;
        r.liveExtraMB = (memtrack::current() - base) / MB;
        r.passed = groups.first.size();
        r.failed = groups.second.size();
        if (keepPassed) { *keepPassed = move(groups.first); *keepFailed = move(groups.second); }
    } else {
        Classroom<C> failed = room.extractFailed(m, impl);
        r.seconds = t.elapsed();
        r.peakExtraMB = (memtrack::peak() - base) / MB;
        r.liveExtraMB = (memtrack::current() - base) / MB;
        r.passed = room.size();
        r.failed = failed.size();
        if (keepPassed) { *keepPassed = move(room); *keepFailed = move(failed); }
    }
    return r;
}

template <class C>
ProcessSummary processFileT(const filesystem::path& inPath, const filesystem::path& passedPath,
                            const filesystem::path& failedPath, ContainerKind kind, Strategy st,
                            Impl impl, Method m, SortOrder order, ostream& log) {
    log << "\n=== " << pathText(inPath.filename()) << "  [" << name(kind) << ", strategy " << name(st)
        << ", " << name(impl) << "] ===\n" << fixed << setprecision(3);
    Timer total, t;

    Classroom<C> room;
    room.loadFromFile(inPath);
    const size_t all = room.size();
    log << "Read file:           " << t.elapsed() << " s\n" << flush;

    t.reset();
    room.sort(order, m);
    log << "Sort:                " << t.elapsed() << " s\n" << flush;

    const double baseMB = memtrack::current() / MB;
    Classroom<C> passed, failed;
    Result r = divide(room, st, impl, m, &passed, &failed);
    log << "Divide into groups:  " << r.seconds << " s\n"
        << setprecision(1)
        << "Memory:              students " << baseMB << " MB, +" << r.peakExtraMB
        << " MB peak and +" << r.liveExtraMB << " MB left after dividing\n" << setprecision(3) << flush;

    t.reset();
    passed.saveToFile(passedPath, m);
    failed.saveToFile(failedPath, m);
    log << "Write 2 files:       " << t.elapsed() << " s\n";

    log << "Total:               " << total.elapsed() << " s\n"
        << "Students: " << all << "  passed: " << r.passed << " (" << pathText(passedPath) << ")"
        << "  failed: " << r.failed << " (" << pathText(failedPath) << ")\n" << flush;

    ProcessSummary summary;
    summary.total = all;
    summary.passed = r.passed;
    summary.failed = r.failed;
    return summary;
}

struct Row { ContainerKind kind; Strategy st; Impl impl; bool skipped; Result r; };

template <class C>
void benchmarkT(const filesystem::path& inPath, ContainerKind kind, Method m, SortOrder order,
                vector<Row>& rows, ostream& log) {
    Classroom<C> base;
    Timer t;
    base.loadFromFile(inPath);
    log << "  " << name(kind) << ": read " << t.elapsed() << " s";
    t.reset();
    base.sort(order, m);
    log << ", sort " << t.elapsed() << " s\n" << flush;

    for (Impl impl : {Impl::Manual, Impl::Algorithm}) {
        rows.push_back({kind, Strategy::CopyToTwo, impl, false,
                        divide(base, Strategy::CopyToTwo, impl, m)});

        bool skip = impl == Impl::Manual && kind != ContainerKind::List && base.size() > NAIVE_ERASE_LIMIT;
        if (skip) {
            rows.push_back({kind, Strategy::MoveToOne, impl, true, {}});
            continue;
        }
        Classroom<C> copy = base;               // strategy 2 destroys its input, so use a copy
        rows.push_back({kind, Strategy::MoveToOne, impl, false,
                        divide(copy, Strategy::MoveToOne, impl, m)});
    }
}

} // namespace

void generateAllFiles(ostream& log) {
    StudentGenerator gen;
    for (size_t n : FILE_SIZES) {
        string path = makeFileName("students", n);
        Timer t;
        gen.generateFile(path, n);
        log << "Generated " << setw(10) << n << " records -> " << path
            << "  (" << fixed << setprecision(3) << t.elapsed() << " s)\n" << flush;
    }
}

ProcessSummary processFile(const filesystem::path& inPath, const filesystem::path& passedPath,
                           const filesystem::path& failedPath, ContainerKind kind, Strategy st,
                           Impl impl, Method m, SortOrder order, ostream& log) {
    switch (kind) {
    case ContainerKind::Vector:
        return processFileT<vector<Student>>(inPath, passedPath, failedPath, kind, st, impl, m, order, log);
    case ContainerKind::List:
        return processFileT<list<Student>>  (inPath, passedPath, failedPath, kind, st, impl, m, order, log);
    case ContainerKind::Deque:
        return processFileT<deque<Student>> (inPath, passedPath, failedPath, kind, st, impl, m, order, log);
    }
    throw invalid_argument("Unknown container type");
}

void benchmarkFile(const filesystem::path& inPath, Method m, SortOrder order, ostream& log) {
    log << "\n=== Benchmark: " << pathText(inPath.filename()) << " ===\n" << fixed << setprecision(3) << flush;
    vector<Row> rows;
    benchmarkT<vector<Student>>(inPath, ContainerKind::Vector, m, order, rows, log);
    benchmarkT<list<Student>>  (inPath, ContainerKind::List,   m, order, rows, log);
    benchmarkT<deque<Student>> (inPath, ContainerKind::Deque,  m, order, rows, log);

    log << "\n" << left << setw(8) << "Cont." << setw(15) << "Strategy" << setw(11) << "Impl."
        << right << setw(11) << "Divide [s]" << setw(13) << "+Peak [MB]" << setw(13) << "+Left [MB]"
        << setw(10) << "Passed" << setw(10) << "Failed" << "\n" << string(91, '-') << "\n";
    for (const Row& row : rows) {
        log << left << setw(8) << name(row.kind) << setw(15) << name(row.st) << setw(11) << name(row.impl);
        if (row.skipped) {
            log << right << "   skipped (O(n^2) erase, n > " << NAIVE_ERASE_LIMIT << ")\n";
            continue;
        }
        log << right << setw(11) << setprecision(4) << row.r.seconds
            << setw(13) << setprecision(1) << row.r.peakExtraMB
            << setw(13) << row.r.liveExtraMB
            << setw(10) << row.r.passed << setw(10) << row.r.failed << "\n";
    }
    log << flush;
}
