#include <stdio.h>
#include <windows.h>
#include <string.h>

int main()
{
    HANDLE pipeRead, pipeWrite;
    DWORD bytesWritten, bytesRead;
    char message[] = "Hello from Child Process";
    char buffer[100];

    SECURITY_ATTRIBUTES sa;

    sa.nLength = sizeof(SECURITY_ATTRIBUTES);
    sa.bInheritHandle = TRUE;
    sa.lpSecurityDescriptor = NULL;

    if (!CreatePipe(&pipeRead, &pipeWrite, &sa, 0))
    {
        printf("Pipe creation failed\n");
        return 1;
    }

    printf("Child Process: Sending message...\n");

    WriteFile(
        pipeWrite,
        message,
        strlen(message) + 1,
        &bytesWritten,
        NULL
    );

    CloseHandle(pipeWrite);

    ReadFile(
        pipeRead,
        buffer,
        sizeof(buffer),
        &bytesRead,
        NULL
    );

    printf("Message received from child: %s\n", buffer);

    CloseHandle(pipeRead);

    return 0;
}