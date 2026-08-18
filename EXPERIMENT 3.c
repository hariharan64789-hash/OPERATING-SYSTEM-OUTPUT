#include <stdio.h>
#include <windows.h>

int main(int argc, char *argv[])
{
    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    char commandLine[500];
    char exePath[MAX_PATH];

    if (argc > 1)
    {
        printf("\nCHILD PROCESS\n");
        printf("Child PID : %lu\n", GetCurrentProcessId());
        printf("Parent PID : %lu\n", GetCurrentProcessId());

        return 0;
    }

    printf("PARENT PROCESS\n");
    printf("Parent PID : %lu\n", GetCurrentProcessId());

    GetModuleFileNameA(NULL, exePath, MAX_PATH);

    sprintf(commandLine, "\"%s\" child", exePath);

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);

    ZeroMemory(&pi, sizeof(pi));

    if (!CreateProcessA(
            NULL,
            commandLine,
            NULL,
            NULL,
            FALSE,
            0,
            NULL,
            NULL,
            &si,
            &pi))
    {
        printf("Process Creation Failed\n");
        return 1;
    }

    printf("Child PID : %lu\n", pi.dwProcessId);

    WaitForSingleObject(pi.hProcess, INFINITE);

    printf("\nChild Process Completed\n");

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}