
#include <stdio.h>

#define MAX 8

// Function prototypes
int validate(int a[], int n);
int findPeak(int a[], int n, int *hour, int *level);
int calculateAlert(int peak, int threshold, int *alert);

int validate(int a[], int n)
{
    int i, found = 0;

    if (n < 1 || n > MAX)
        return 0;

    for (i = 0; i < n; i++)
    {
        if (a[i] < -1)
            return 0;

        if (a[i] != -1)
            found = 1;
    }

    return found;
}

// Find maximum rainfall and its hour
int findPeak(int a[], int n, int *hour, int *level)
{
    int i;
    int max = -1;
    int peakHour = -1;

    for (i = 0; i < n; i++)
    {
        if (a[i] != -1 && a[i] > max)
        {
            max = a[i];
            peakHour = i + 1;
        }
    }

    if (peakHour == -1)
        return 0;

    // Update both outputs only after success
    *hour = peakHour;
    *level = max;

    return 1;
}

// Calculate alert level
int calculateAlert(int peak, int threshold, int *alert)
{
    int result;

    if (threshold < 0 || peak < 0)
        return 0;

    if (peak >= threshold)
        result = 2;
    else
        result = 0;

    *alert = result;

    return 1;
}

int main()
{
    int a[MAX];
    int n, i, threshold;

    int peakHour, peakLevel, alert;

    // Temporary variables
    int tempHour, tempLevel, tempAlert;

    printf("Enter number of hours: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of hours\n");
        return 0;
    }

    printf("Enter rainfall values (-1 for missing):\n");

    for (i = 0; i < n; i++)
        scanf("%d", &a[i]);

    printf("Enter alert threshold: ");
    scanf("%d", &threshold);

    // Validate before updating caller outputs
    if (!validate(a, n))
    {
        printf("Validation failed\n");
        return 0;
    }

    // Calculate intermediate peak result
    if (!findPeak(a, n, &tempHour, &tempLevel))
    {
        printf("Peak detection failed\n");
        return 0;
    }

    // Calculate alert
    if (!calculateAlert(tempLevel, threshold, &tempAlert))
    {
        printf("Alert calculation failed\n");
        return 0;
    }

    // Commit all results together after success
    peakHour = tempHour;
    peakLevel = tempLevel;
    alert = tempAlert;

    printf("\nPeak hour = %d\n", peakHour);
    printf("Peak level = %d\n", peakLevel);

    if (alert == 2)
        printf("Alert = CRITICAL\n");
    else
        printf("Alert = NORMAL\n");

    return 0;
}
