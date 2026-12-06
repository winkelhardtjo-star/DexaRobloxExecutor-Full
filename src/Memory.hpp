#pragma once
#include <Windows.h>
#include <TlHelp32.h>
#include <string>
#include <vector>

class Memory {
public:
    HANDLE hProcess = nullptr;
    uintptr_t baseAddress = 0;
    DWORD processId = 0;

    bool Attach(const std::wstring& processName);
    void Detach();

    template<typename T>
    T Read(uintptr_t address) {
        T buffer{};
        ReadProcessMemory(hProcess, (LPCVOID)address, &buffer, sizeof(T), nullptr);
        return buffer;
    }

    template<typename T>
    bool Write(uintptr_t address, const T& value) {
        return WriteProcessMemory(hProcess, (LPVOID)address, &value, sizeof(T), nullptr);
    }

    std::string ReadString(uintptr_t address, size_t maxLen = 64);
    uintptr_t GetModuleBase(const std::wstring& moduleName);

private:
    DWORD GetProcessId(const std::wstring& processName);
};
