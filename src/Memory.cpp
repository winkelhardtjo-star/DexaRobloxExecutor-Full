#include "Memory.hpp"
#include <iostream>

DWORD Memory::GetProcessId(const std::wstring& processName) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;

    PROCESSENTRY32W entry;
    entry.dwSize = sizeof(PROCESSENTRY32W);

    if (Process32FirstW(snapshot, &entry)) {
        do {
            if (processName == entry.szExeFile) {
                CloseHandle(snapshot);
                return entry.th32ProcessID;
            }
        } while (Process32NextW(snapshot, &entry));
    }

    CloseHandle(snapshot);
    return 0;
}

bool Memory::Attach(const std::wstring& processName) {
    processId = GetProcessId(processName);
    if (!processId) return false;

    hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, processId);
    if (!hProcess) return false;

    baseAddress = GetModuleBase(processName);
    return baseAddress != 0;
}

void Memory::Detach() {
    if (hProcess) {
        CloseHandle(hProcess);
        hProcess = nullptr;
    }
    baseAddress = 0;
    processId = 0;
}

uintptr_t Memory::GetModuleBase(const std::wstring& moduleName) {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, processId);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;

    MODULEENTRY32W entry;
    entry.dwSize = sizeof(MODULEENTRY32W);

    if (Module32FirstW(snapshot, &entry)) {
        do {
            if (moduleName == entry.szModule) {
                CloseHandle(snapshot);
                return (uintptr_t)entry.modBaseAddr;
            }
        } while (Module32NextW(snapshot, &entry));
    }

    CloseHandle(snapshot);
    return 0;
}

std::string Memory::ReadString(uintptr_t address, size_t maxLen) {
    std::string result;
    char buffer[256] = {};
    size_t len = (maxLen < 256) ? maxLen : 255;
    ReadProcessMemory(hProcess, (LPCVOID)address, buffer, len, nullptr);
    result = buffer;
    return result;
}
