#pragma once
#include "Classroom.h"

const vector<size_t> FILE_SIZES = {10000, 100000, 1000000, 10000000};

enum class ContainerKind { Vector = 1, List = 2, Deque = 3 };

// Student counts after processing one file.
struct ProcessSummary { size_t total = 0, passed = 0, failed = 0; };

// All functions write their progress, times and tables to 'log' (the console by default, the
// Report tab in the Windows Forms version).

// Generates students_<N>.txt in the current folder for every size in FILE_SIZES.
void generateAllFiles(ostream& log = cout);

// Reads 'inPath' into the chosen container, sorts it, divides it with the chosen
// strategy/implementation, writes the passed and failed students to 'passedPath' and
// 'failedPath' and logs the time and memory of every step.
ProcessSummary processFile(const filesystem::path& inPath, const filesystem::path& passedPath,
                           const filesystem::path& failedPath, ContainerKind kind, Strategy st,
                           Impl impl, Method m, SortOrder order, ostream& log = cout);

// Runs every container x strategy x implementation combination on 'inPath' and logs a
// comparison table (no files are written).
void benchmarkFile(const filesystem::path& inPath, Method m, SortOrder order, ostream& log = cout);
