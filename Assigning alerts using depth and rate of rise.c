
#include <stdio.h>

int main()
{
    int n, i;
    float depth, rise;
    int alert = 0;
    int validCount = 0;

    printf("Enter number of records: ");
    scanf("%d", &n);

    for (i = 1; i <= n; i++)
    {
        printf("Enter depth and rise for record %d: ", i);
        scanf("%f%f", &depth, &rise);

        // Reject invalid readings
        if (depth < -1 || rise < -1)
        {
            printf("Invalid record rejected\n");
            continue;
        }

        // Both readings are missing
        if (depth == -1 && rise == -1)
        {
            printf("Missing record skipped\n");
            continue;
        }

        validCount++;

        // Critical alert has highest priority
        if ((depth != -1 && depth >= 5) ||
            (rise != -1 && rise >= 2))
        {
            alert = 2;
        }
        else if (alert < 2 &&
                ((depth != -1 && depth >= 3) ||
                 (rise != -1 && rise >= 1)))
        {
            alert = 1;
        }
    }

    printf("\nTotal valid records = %d\n", validCount);

    if (alert == 2)
        printf("Final Alert: CRITICAL\n");
    else if (alert == 1)
        printf("Final Alert: AMBER\n");
    else
        printf("Final Alert: NORMAL\n");

    return 0;
}
