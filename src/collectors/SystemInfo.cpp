#include <windows.h>
#include <iostream>
#include "collectors/SystemInfo.h"

// Turns Windows' numeric code into readable text
static std::string architectureName(WORD code)
{
    switch (code)
    {
    case PROCESSOR_ARCHITECTURE_AMD64: return "x64";
    case PROCESSOR_ARCHITECTURE_ARM64: return "ARM64";
    case PROCESSOR_ARCHITECTURE_INTEL: return "x86";
    default: return "Unknown";
    }
}

// Converts Windows wide text to UTF-8
static std::string toUtf8(const wchar_t* text)
{
    // First call asks how many bytes are needed
    const int size = WideCharToMultiByte(CP_UTF8, 0, text, -1,
                                         nullptr, 0, nullptr, nullptr);
    if (size <= 1) return "";

    std::string result(size, '\0');
    // Second call does the conversion
    WideCharToMultiByte(CP_UTF8, 0, text, -1,
                        &result[0], size, nullptr, nullptr);
    result.resize(size - 1);   // drop the ending zero
    return result;
}

// Reads one text value from HKEY_LOCAL_MACHINE
static std::string readRegistry(const wchar_t* key, const wchar_t* name)
{
    wchar_t buffer[256] = {};
    DWORD bytes = sizeof(buffer);

    const LSTATUS status = RegGetValueW(HKEY_LOCAL_MACHINE, key, name,
                                        RRF_RT_REG_SZ, nullptr, buffer, &bytes);

    return status == ERROR_SUCCESS ? toUtf8(buffer) : "Unavailable";
}

SystemInfo collectSystemInfo()
{
    SystemInfo info;

    SYSTEM_INFO system = {};          // {} sets every field to zero
    GetNativeSystemInfo(&system);     // Windows fills the struct
    info.architecture = architectureName(system.wProcessorArchitecture);
    info.logicalProcessors = system.dwNumberOfProcessors;

    MEMORYSTATUSEX memory = {};
    memory.dwLength = sizeof(memory); // required: tells Windows the struct's size
    if (GlobalMemoryStatusEx(&memory))
    {
        info.totalRamBytes = memory.ullTotalPhys;
        info.ramAvailable = true;
    }
    else
    {
        std::cerr << "Memory query failed, error " << GetLastError() << '\n';
    }
        info.cpuName = readRegistry(
        L"HARDWARE\\DESCRIPTION\\System\\CentralProcessor\\0",
        L"ProcessorNameString");

    const wchar_t* versionKey =
        L"SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
    info.windowsVersion = readRegistry(versionKey, L"DisplayVersion")
        + " (build " + readRegistry(versionKey, L"CurrentBuildNumber") + ")";
    return info;
}