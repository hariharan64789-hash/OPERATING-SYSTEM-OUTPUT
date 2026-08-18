#include <stdio.h>
#include <windows.h>

DWORD WINAPI thread_function(LPVOID arg)
{
    int i;

    for (i = 1; i <= 5; i++)
    {
        printf("Thread is running: %d\n", i);
        Sleep(1000);
    }

    return 0;
}

int main()
{
    HANDLE thread;

    printf("Main thread started\n");

    thread = CreateThread(
        NULL,
        0,
        thread_function,
        NULL,
        0,
        NULL
    );

    if (thread == NULL)
    {
        printf("Thread creation failed\n");
        return 1;
    }

    WaitForSingleObject(thread, INFINITE);

    CloseHandle(thread);

    printf("Main thread completed\n");

    return 0;
}