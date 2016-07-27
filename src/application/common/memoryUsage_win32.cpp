#include "memoryUsage.h"

#include <windows.h>
#include <tchar.h>
#include <stdio.h>
#include <psapi.h>
#include <thread>
#include <chrono>
#include <tlhelp32.h>

namespace piper {

unsigned int getMemoryUsage() {
    DWORD aProcesses[1024], cbNeeded;

    if (!EnumProcesses(aProcesses, sizeof(aProcesses), &cbNeeded))
        return 0;

    unsigned int nbByte =0;

    HANDLE hProcess;
    PROCESS_MEMORY_COUNTERS pmc;
    TCHAR nameProc[MAX_PATH];

    PROCESSENTRY32 entry;
    entry.dwSize = sizeof(PROCESSENTRY32);

    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);

    if (Process32First(snapshot, &entry) == TRUE)
    {
        while (Process32Next(snapshot, &entry) == TRUE)
        {
            //Find the process called "piper.exe"
            if (stricmp(entry.szExeFile, "piper.exe") == 0)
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
