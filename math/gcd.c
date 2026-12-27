#include <stdio.h>

// Euclid's algorithm
unsigned int GCD(unsigned int x, unsigned int y)
{
    if (y == 0)
        return x;
    return GCD(y, x % y);
}

int main()
{
    int a, b;
    printf("Input two numbers:\n");
    if (scanf("%d %d", &a, &b) != 2)
        return 1;

    // Unsigned arithmetic also represents the magnitude of INT_MIN.
    unsigned int x = a < 0 ? 0u - (unsigned int)a : (unsigned int)a;
    unsigned int y = b < 0 ? 0u - (unsigned int)b : (unsigned int)b;
    printf("Greatest common divisor: %u\n", GCD(x, y));
}
