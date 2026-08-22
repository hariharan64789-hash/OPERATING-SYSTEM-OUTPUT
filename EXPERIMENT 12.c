#include <stdio.h>

int main()
{
    int pages[50], frames[10];
    int n, f;
    int i, j, k = 0;
    int fault = 0, found;

    printf("Enter Number of Pages: ");
    scanf("%d", &n);

    printf("Enter Reference String:\n");
    for (i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }

    printf("Enter Number of Frames: ");
    scanf("%d", &f);

    // Initialize frames
    for (i = 0; i < f; i++)
    {
        frames[i] = -1;
    }

    // FIFO Page Replacement
    for (i = 0; i < n; i++)
    {
        found = 0;

        // Check if page is already present
        for (j = 0; j < f; j++)
        {
            if (frames[j] == pages[i])
            {
                found = 1;
                break;
            }
        }

        // Page fault
        if (found == 0)
        {
            frames[k] = pages[i];
            k = (k + 1) % f;
            fault++;
        }
    }

    printf("Total Page Faults = %d\n", fault);

    return 0;
}