/**
 * @file
 * @brief [Longest Bitonic
 * Subsequence](https://en.wikipedia.org/wiki/Longest_increasing_subsequence#Longest_bitonic_subsequence)
 * algorithm
 * @details
 * A bitonic subsequence is a subsequence that first strictly increases and
 * then strictly decreases. Either the increasing or the decreasing part may be
 * empty, so a strictly increasing or a strictly decreasing subsequence is also
 * bitonic.
 *
 * The algorithm fills two dynamic-programming tables:
 * 1. increasing[i] holds the length of the longest strictly increasing
 *    subsequence of a[0..i] that ends at index i.
 * 2. decreasing[i] holds the length of the longest strictly decreasing
 *    subsequence of a[i..n-1] that starts at index i.
 *
 * For each index i treated as the peak, the bitonic length is
 * increasing[i] + decreasing[i] - 1, because the peak is counted in both
 * tables. The answer is the maximum of that value over all indices.
 *
 * Time complexity: O(n^2). Space complexity: O(n).
 * @author [hhxpoint](https://github.com/hhxpoint)
 */

#include <assert.h>  /* for asserts */
#include <stdio.h>   /* for io operations */
#include <stdlib.h>  /* for memory allocation */

/**
 * @brief Compute the length of the longest bitonic subsequence of an array.
 * @param a the input array
 * @param n number of elements in @a a
 * @returns the length of the longest bitonic subsequence, or -1 on allocation
 * failure
 */
int longest_bitonic_subsequence(const int *a, int n)
{
    if (a == NULL || n <= 0)
    {
        return 0;
    }

    /* increasing[i]: length of the longest strictly increasing subsequence
       of a[0..i] ending at index i. */
    int *increasing = (int *)malloc((size_t)n * sizeof(int));
    /* decreasing[i]: length of the longest strictly decreasing subsequence
       of a[i..n-1] starting at index i. */
    int *decreasing = (int *)malloc((size_t)n * sizeof(int));

    if (increasing == NULL || decreasing == NULL)
    {
        free(increasing);
        free(decreasing);
        return -1;
    }

    for (int i = 0; i < n; i++)
    {
        increasing[i] = 1;
        for (int j = 0; j < i; j++)
        {
            if (a[i] > a[j] && increasing[i] < increasing[j] + 1)
            {
                increasing[i] = increasing[j] + 1;
            }
        }
    }

    for (int i = n - 1; i >= 0; i--)
    {
        decreasing[i] = 1;
        for (int j = i + 1; j < n; j++)
        {
            if (a[i] > a[j] && decreasing[i] < decreasing[j] + 1)
            {
                decreasing[i] = decreasing[j] + 1;
            }
        }
    }

    int result = 1;
    for (int i = 0; i < n; i++)
    {
        const int total = increasing[i] + decreasing[i] - 1;
        if (total > result)
        {
            result = total;
        }
    }

    free(increasing);
    free(decreasing);
    return result;
}

/**
 * @brief Self-test implementations
 * @returns void
 */
static void test()
{
    /* Classic bitonic input: {1, 2, 10, 5, 2, 1} */
    assert(longest_bitonic_subsequence((int[]){1, 11, 2, 10, 4, 5, 2, 1}, 8) == 6);

    /* Strictly increasing: the decreasing part is empty. */
    assert(longest_bitonic_subsequence((int[]){1, 2, 3, 4, 5}, 5) == 5);

    /* Strictly decreasing: the increasing part is empty. */
    assert(longest_bitonic_subsequence((int[]){5, 4, 3, 2, 1}, 5) == 5);

    /* All elements equal: only one element can be used. */
    assert(longest_bitonic_subsequence((int[]){1, 1, 1}, 3) == 1);

    /* Single element. */
    assert(longest_bitonic_subsequence((int[]){7}, 1) == 1);

    /* Empty array. */
    assert(longest_bitonic_subsequence(NULL, 0) == 0);

    /* Peak in the middle: {3, 7, 9, 6, 2, 1} */
    assert(longest_bitonic_subsequence((int[]){12, 3, 10, 7, 9, 6, 2, 1}, 8) == 6);

    /* A full bitonic mountain. */
    assert(longest_bitonic_subsequence((int[]){10, 20, 30, 40, 30, 20, 10}, 7) == 7);

    /* Duplicated prefix before the mountain. */
    assert(longest_bitonic_subsequence((int[]){2, 2, 2, 3, 1}, 5) == 3);

    /* Large input: 500 elements rising 1..250 then falling 250..1. The peak
       value appears twice, so strict monotonicity keeps only one of them and
       the answer is 499. Guards against a fixed-size internal buffer. */
    {
        enum { BIG = 500 };
        int *big = (int *)malloc(BIG * sizeof(int));
        assert(big != NULL);
        for (int i = 0; i < BIG / 2; i++)
        {
            big[i] = i + 1;
            big[BIG / 2 + i] = BIG / 2 - i;
        }
        assert(longest_bitonic_subsequence(big, BIG) == BIG - 1);
        free(big);
    }

    printf("All tests have successfully passed!\n");
}

/**
 * @brief Main function
 * @returns 0 on exit
 */
int main()
{
    test();  /* run self-test implementations */
    return 0;
}
