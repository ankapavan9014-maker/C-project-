
#include <stdio.h>
#include <string.h>

int readLabel(char str[], int size)
{
    char temp[128];
    int len;

    if (fgets(temp, sizeof(temp), stdin) == NULL)
        return 0;

    len = strlen(temp);

    // Check whether the entire line was read
    if (len > 0 && temp[len - 1] == '\n')
    {
        temp[--len] = '\0';
    }
    else if (!feof(stdin))
    {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        return 0;
    }

    // Reject empty input
    if (len == 0 || len >= size)
        return 0;

    strcpy(str, temp);
    return 1;
}

int main()
{
    char site1[32], site2[32];
    char display[32];
    int result;

    printf("Enter first site label: ");

    if (!readLabel(site1, 32))
    {
        printf("Invalid first label\n");
        return 0;
    }

    printf("Enter second site label: ");

    if (!readLabel(site2, 32))
    {
        printf("Invalid second label\n");
        return 0;
    }

    // Compare complete labels
    result = strcmp(site1, site2);

    if (result == 0)
        printf("Both site labels are equal\n");
    else
        printf("Site labels are different\n");

    // Attach bounded alert suffix
    if (snprintf(display, sizeof(display),
                 "%s [ALERT]", site1) >= sizeof(display))
    {
        printf("Display buffer is too small\n");
    }
    else
    {
        printf("Alert display: %s\n", display);
    }

    return 0;
}
