#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <winternl.h>
#include "MinHook.h"

typedef NTSTATUS(NTAPI *NtWaitForSingleObject_t)(
    HANDLE Handle,
    BOOLEAN Alertable,
    PLARGE_INTEGER Timeout);

static NtWaitForSingleObject_t RealNtWaitForSingleObject = NULL;

static DWORD g_wait_ms = 15;
static LONG g_wait_inited = 0;

static void init_wait_ms(void)
{
    if (InterlockedCompareExchange(&g_wait_inited, 1, 0) == 0)
    {
        CHAR buf[32];
        DWORD n = GetEnvironmentVariableA("NTWAIT_MS", buf, sizeof(buf));
        if (n && n < sizeof(buf))
        {
            DWORD v = 0;
            for (DWORD i = 0; i < n; i++)
            {
                CHAR c = buf[i];
                if (c < '0' || c > '9')
                    return;
                v = v * 10 + (DWORD)(c - '0');
            }
            if (v)
                g_wait_ms = v;
        }
    }
}

NTSTATUS NTAPI HookedNtWaitForSingleObject(
    HANDLE Handle,
    BOOLEAN Alertable,
    PLARGE_INTEGER Timeout)
{
    if (!g_wait_inited)
        init_wait_ms();

    LONGLONG minWait = -(LONGLONG)g_wait_ms * 10000LL;

    LARGE_INTEGER newTimeout;
    PLARGE_INTEGER pTimeoutToUse = Timeout;

    if (Timeout == NULL)
    {
        return RealNtWaitForSingleObject(Handle, Alertable, NULL);
    }

    if (Timeout->QuadPart > 0)
    {
        return RealNtWaitForSingleObject(Handle, Alertable, Timeout);
    }

    if (Timeout->QuadPart == 0)
    {
        newTimeout.QuadPart = minWait;
        pTimeoutToUse = &newTimeout;
    }
    else
    {
        if (Timeout->QuadPart > minWait)
        {
            newTimeout.QuadPart = minWait;
            pTimeoutToUse = &newTimeout;
        }
        else
        {
            pTimeoutToUse = Timeout;
        }
    }

    return RealNtWaitForSingleObject(Handle, Alertable, pTimeoutToUse);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID reserved)
{
    if (reason == DLL_PROCESS_ATTACH)
    {

        MH_Initialize();

        HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
        if (hNtdll)
        {
            LPVOID pWait1 = GetProcAddress(hNtdll, "NtWaitForSingleObject");
            if (pWait1)
            {
                MH_CreateHook(pWait1, HookedNtWaitForSingleObject, (LPVOID *)&RealNtWaitForSingleObject);
                MH_EnableHook(pWait1);
            }
        }
    }
    else if (reason == DLL_PROCESS_DETACH)
    {
        MH_Uninitialize();
    }

    return TRUE;
}
