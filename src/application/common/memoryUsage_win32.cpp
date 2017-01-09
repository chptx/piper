#include "memoryUsage.h"

#include <windows.h>
#include <tchar.h>
#include <stdio.h>
#include <psapi.h>
#include <thread>
#include <chrono>
#include <tlhelp32.h>
#include <cstring>
#include <algorithm>

namespace piper {

    size_t getMemoryUsage() {
        PROCESS_MEMORY_COUNTERS pmc;
        GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc));
        return pmc.WorkingSetSize;
    }
}
