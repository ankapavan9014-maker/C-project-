
#include <stdio.h>

int main()
{
    int id[8], rain[8][8];
    int total[8] = {0};
    int valid[8] = {0};
    int n, h, i, j, k;
    int duplicate;
    int max = -1;

    printf("Enter number of sectors and hours: ");
    scanf("%d%d", &n, &h);

    if (n < 1 || n > 8 || h < 1 || h > 8)
    {
        printf("Invalid matrix size\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter sector ID: ");
        scanf("%d", &id[i]);

        printf("Enter rainfall values:\n");

        for (j = 0; j < h; j++)
            scanf("%d", &rain[i][j]);
    }

    // Calculate sector totals
    for (i = 0; i < n; i++)
    {
        duplicate = 0;

        // Check duplicate sector ID
        for (k = 0; k < i; k++)
        {
            if (id[i] == id[k])
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            printf("Duplicate sector ID %d rejected\n", id[i]);
            continue;
        }

        for (j = 0; j < h; j++)
        {
            if (rain[i][j] < -1)
            {
                printf("Invalid rainfall value\n");
                return 0;
            }

            if (rain[i][j] != -1)
            {
                total[i] += rain[i][j];
                valid[i] = 1;
            }
        }

        if (valid[i] && total[i] > max)
            max = total[i];
    }

    printf("\nSector rainfall totals:\n");

    for (i = 0; i < n; i++)
    {
        if (valid[i])
            printf("Sector %d = %d\n", id[i], total[i]);
        else
            printf("Sector %d = No valid total\n", id[i]);
    }

    if (max == -1)
    {
        printf("\nNo valid rainfall records\n");
    }
    else
    {
        printf("\nSector(s) with highest rainfall:\n");

        for (i = 0; i < n; i++)
        {
            if (valid[i] && total[i] == max)
                printf("Sector %d = %d\n", id[i], total[i]);
        }
    }

    return 0;
}
