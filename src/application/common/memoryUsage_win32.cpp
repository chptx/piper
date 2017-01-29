#include "memoryUsage.h"

#include <windows.h>
#include <psapi.h>

namespace piper {

    size_t getMemoryUsage() {
        PROCESS_MEMORY_COUNTERS pmc;
        GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc));
        return pmc.WorkingSetSize;
    }
}
