#include <windows.h>
#include <stdio.h>

void inject_dll(HANDLE hProcess, const char *dllPath)
{
    SIZE_T len = strlen(dllPath) + 1;

    LPVOID addr = VirtualAllocEx(
        hProcess,
        NULL,
        len,
        MEM_COMMIT | MEM_RESERVE,
        PAGE_READWRITE);

    WriteProcessMemory(hProcess, addr, dllPath, len, NULL);

    HMODULE hKernel = GetModuleHandleA("kernel32.dll");

    LPVOID loadlib = GetProcAddress(hKernel, "LoadLibraryA");

    HANDLE hThread = CreateRemoteThread(
        hProcess,
        NULL,
        0,
        (LPTHREAD_START_ROUTINE)loadlib,
        addr,
        0,
        NULL);

    WaitForSingleObject(hThread, INFINITE);
}

int main(int argc, char *argv[])
{
    char cmdline[4096] = {0};
    strcat(cmdline, "plutonium-bootstrapper-win32.exe");

    for (int i = 1; i < argc; i++)
    {
        strcat(cmdline, " ");
        strcat(cmdline, argv[i]);
    }

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    ZeroMemory(&si, sizeof(si));
    ZeroMemory(&pi, sizeof(pi));
    si.cb = sizeof(si);

    BOOL ok = CreateProcessA(
        NULL,
        cmdline,
        NULL,
        NULL,
        FALSE,
        CREATE_SUSPENDED,
        NULL,
        NULL,
        &si,
        &pi);

    char dllpath[MAX_PATH];
    GetFullPathNameA("hook.dll", MAX_PATH, dllpath, NULL);
    inject_dll(pi.hProcess, "hook.dll");

    ResumeThread(pi.hThread);

    WaitForSingleObject(pi.hProcess, INFINITE);
    return 0;
}
