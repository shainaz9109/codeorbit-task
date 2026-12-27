/* CodeOrbit Tech - Task 1: Basic Console Application
   Menu-driven calculator with basic input validation. */

#include <stdio.h>

int main(void)
{
    int choice;
    double a, b;

    do {
        printf("\n--- SIMPLE CALCULATOR ---\n");
        printf("1. Addition\n2. Subtraction\n3. Multiplication\n");
        printf("4. Division\n5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            return 1;
        }

        if (choice >= 1 && choice <= 4) {
            printf("Enter two numbers: ");
            if (scanf("%lf %lf", &a, &b) != 2) {
                printf("Invalid number input.\n");
                return 1;
            }
        }

        switch (choice) {
            case 1: printf("Result = %.2f\n", a + b); break;
            case 2: printf("Result = %.2f\n", a - b); break;
            case 3: printf("Result = %.2f\n", a * b); break;
            case 4:
                if (b == 0)
                    printf("Cannot divide by zero.\n");
                else
                    printf("Result = %.2f\n", a / b);
                break;
            case 5: printf("Thank you!\n"); break;
            default: printf("Invalid choice. Choose 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}
