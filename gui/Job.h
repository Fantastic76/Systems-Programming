#pragma once

namespace SD1Gui {

    // Work that runs on the background thread, so the window stays responsive.
    public enum class JobKind { Process, Benchmark, Generate, Encrypt, Decrypt, OpenEncrypted };

    // The parameters of one background job and, after it has run, its results.
    public ref class Job sealed
    {
    public:
        Job(JobKind kind) : Kind(kind) {}

        JobKind Kind;

        // Parameters
        System::String^ InPath;          // file that is read
        System::String^ OutPath;         // passed students / generated file / encrypted or decrypted file
        System::String^ OutPath2;        // failed students (Process only)
        System::String^ Key;             // encryption key (Encrypt, Decrypt, OpenEncrypted)
        long long Count;                 // number of students (Generate)
        int ContainerChoice;             // 1 vector, 2 list, 3 deque
        int StrategyChoice;              // 1 copy into two containers, 2 move failed into one container
        int ImplChoice;                  // 1 manual loops, 2 <algorithm>
        int GradeChoice;                 // 1 average, 2 median
        int SortChoice;                  // 1 name, 2 highest grade, 3 lowest grade

        // Results
        System::String^ Error;           // engine error message, nullptr on success
        long long Total;
        long long Passed;
        long long Failed;
        double Seconds;
    };
}
