#include "UpdateMemoryUsageThread.h"
#include <QtCore>
#include <windows.h>
#include <tchar.h>
#include <stdio.h>
#include <psapi.h>
#include <thread>
#include <chrono>
#include <tlhelp32.h>


//Thread main loop
void UpdateMemoryUsageThread::run()
{
    while (true) {
        DWORD aProcesses[1024], cbNeeded, cProcesses;
        unsigned int i;

        if (!EnumProcesses(aProcesses, sizeof(aProcesses), &cbNeeded))
        {
            return;
        }

        //Get memory information about piper.exe
        GetPiperMemoryInfo();
        //Refresh rate
        this->sleep(5);
    }
}

//Get piper memory use information
void UpdateMemoryUsageThread::GetPiperMemoryInfo()
{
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
                    emit memoryUsageUpdated(QVariant (pmc.PagefileUsage / 1024000));
                }
                CloseHandle(hProcess);
            }
        }
    }
    CloseHandle(snapshot);
}

