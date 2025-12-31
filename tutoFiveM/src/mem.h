#pragma once
#include <windows.h>
#include <TlHelp32.h>
#include <string>
#include <iostream>

HANDLE hProc = INVALID_HANDLE_VALUE;

DWORD getPid(const std::wstring proc) {
    DWORD pid = 0;
    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32 procEntry = {};
    procEntry.dwSize = sizeof(procEntry);

    if (Process32First(hSnap, &procEntry)) {
        do {
            if (wcscmp(procEntry.szExeFile, proc.c_str()) == 0) {
                pid = procEntry.th32ProcessID;
                break;
            }
        } while (Process32Next(hSnap, &procEntry));
    }
    CloseHandle(hSnap);
    return pid;
}

uintptr_t attach(DWORD pid, const std::wstring proc) {
    HANDLE hSnapMod = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    uintptr_t base = 0;

    if (hSnapMod == INVALID_HANDLE_VALUE) return 0;

    MODULEENTRY32 modEntry = {};
    modEntry.dwSize = sizeof(modEntry);

    if (Module32First(hSnapMod, &modEntry)) {
        do {
            if (wcscmp(modEntry.szModule, proc.c_str()) == 0) {
                base = (uintptr_t)modEntry.modBaseAddr;
                break;
            }
        } while (Module32Next(hSnapMod, &modEntry));
    }
    CloseHandle(hSnapMod);

    if (!base) return 0;

    hProc = OpenProcess(PROCESS_ALL_ACCESS, false, pid);
    if (!hProc || hProc == INVALID_HANDLE_VALUE) {
        std::cerr << "<->OpenProcess a echoue\n";
        return 0;
    }

    return base;
} 

namespace mem {
    template <typename T>
    inline T read(uintptr_t address) {
        T buffer{};
        ReadProcessMemory(hProc, (LPCVOID)address, &buffer, sizeof(buffer), nullptr);
        return buffer;
    }
    template <typename T>
    inline bool write(uintptr_t address, const T& value) {
        return WriteProcessMemory(hProc, (LPVOID)address, &value, sizeof(value), nullptr);
    }
}