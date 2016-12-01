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
        DWORD aProcesses[1024], cbNeeded;

        if (!EnumProcesses(aProcesses, sizeof(aProcesses), &cbNeeded))
            return 0;

        size_t nbByte =0;

        PROCESS_MEMORY_COUNTERS pmc;

        PROCESSENTRY32 entry;
        entry.dwSize = sizeof(PROCESSENTRY32);

        HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);

        if (Process32First(snapshot, &entry) == TRUE)
        {
            while (Process32Next(snapshot, &entry) == TRUE)
            {
                //Find the process called "piper.exe"
                std::string exeName = entry.szExeFile;
                std::transform(exeName.begin(), exeName.end(), exeName.begin(), ::tolower);            
                if (exeName.compare("piper.exe") == 0)
                {
                    HANDLE hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, entry.th32ProcessID);
                    if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc)))
                    {
                        //Emit signal with current memory use value
                        nbByte = pmc.PagefileUsage;
                    }
                    CloseHandle(hProcess);
                }
            }
        }
        CloseHandle(snapshot);
        return nbByte;
    }
}
