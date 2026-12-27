/* CodeOrbit Tech - Task 2: Arrays & String Manipulation
   Demonstrates bubble sort, linear search, string reverse and palindrome check. */

#include <stdio.h>
#include <string.h>

int main(void)
{
    int a[50], n, i, j, temp, key, found = 0;
    char str[100], rev[100];
    size_t len;

    printf("Enter array size (1 to 50): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 50) {
        printf("Invalid array size.\n");
        return 1;
    }

    printf("Enter %d integers:\n", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            printf("Invalid array element.\n");
            return 1;
        }
    }

    /* Bubble sort: arrange elements in ascending order. */
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }

    printf("Sorted array: ");
    for (i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");

    /* Linear search in the sorted array. */
    printf("Enter an element to search: ");
    if (scanf("%d", &key) != 1) {
        printf("Invalid search value.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        if (a[i] == key) {
            found = 1;
            break;
        }
    }

    if (found)
        printf("%d was found in the array.\n", key);
    else
        printf("%d was not found in the array.\n", key);

    /* Read one word for the string demonstration. */
    printf("Enter one word (no spaces): ");
    if (scanf("%99s", str) != 1) {
        printf("Invalid string.\n");
        return 1;
    }

    len = strlen(str);
    for (i = 0; i < (int)len; i++)
        rev[i] = str[len - 1 - i];
    rev[len] = '\0';

    printf("Reversed string: %s\n", rev);

    if (strcmp(str, rev) == 0)
        printf("The word is a palindrome.\n");
    else
        printf("The word is not a palindrome.\n");

    return 0;
}
