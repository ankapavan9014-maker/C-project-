
#include <stdio.h>
#include <math.h>

int main()
{
    int a, b, c, H;
    double D, r1, r2, t = -1;

    printf("Enter a, b, c and threshold H: ");
    scanf("%d%d%d%d", &a, &b, &c, &H);

    // Threshold already reached at time zero
    if (c >= H)
    {
        printf("Earliest time = 0 hours\n");
    }
    else if (a == 0)
    {
        // Linear equation
        if (b == 0)
        {
            printf("No solution\n");
        }
        else
        {
            r1 = (double)(H - c) / b;

            if (r1 >= 0 && r1 <= 24)
                printf("Earliest time = %.2lf hours\n", r1);
            else
                printf("No solution in next 24 hours\n");
        }
    }
    else
    {
        // Quadratic equation
        D = (double)b * b - 4.0 * a * (c - H);

        if (D < 0)
        {
            printf("No real roots\n");
        }
        else
        {
            r1 = (-b + sqrt(D)) / (2.0 * a);
            r2 = (-b - sqrt(D)) / (2.0 * a);

            if (r1 >= 0 && r1 <= 24)
                t = r1;

            if (r2 >= 0 && r2 <= 24)
            {
                if (t == -1 || r2 < t)
                    t = r2;
            }

            if (t == -1)
                printf("No solution in next 24 hours\n");
            else
                printf("Earliest time = %.2lf hours\n", t);
        }
    }

    return 0;
}
