#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

HANDLE semaphore;

DWORD WINAPI childProcess(LPVOID arg)
{
    WaitForSingleObject(semaphore, INFINITE);

    printf("Child Process Entering Critical Section\n");
    Sleep(3000);
    printf("Child Process Leaving Critical Section\n");

    ReleaseSemaphore(semaphore, 1, NULL);

    return 0;
}

int main()
{
    HANDLE childThread;

    semaphore = CreateSemaphore(NULL, 1, 1, NULL);

    childThread = CreateThread(NULL, 0, childProcess, NULL, 0, NULL);

    WaitForSingleObject(semaphore, INFINITE);

    printf("Parent Process Entering Critical Section\n");
    Sleep(3000);
    printf("Parent Process Leaving Critical Section\n");

    ReleaseSemaphore(semaphore, 1, NULL);

    WaitForSingleObject(childThread, INFINITE);

    CloseHandle(childThread);
    CloseHandle(semaphore);

    return 0;
}