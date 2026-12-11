
#include <stdio.h>
#include <string.h>

#define MAX 50
#define NAME_LEN 30

int main(void)
{
    char itemName[MAX][NAME_LEN];
    float rentPerDay[MAX];
    char status[MAX][10];
    char customer[MAX][NAME_LEN];
    int count = 0;
    int choice, sno, i;
    float rent;

    while (1)
    {
        printf("\n===== RENTAL SHOP TRACKER =====\n");
        printf("1. Add item\n");
        printf("2. Rent out an item\n");
        printf("3. View all items\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice)
        {
        case 1:
            if (count >= MAX)
            {
                printf("Shop is full! Cannot add more than %d items.\n", MAX);
                break;
            }

            printf("Enter item name: ");
            scanf(" %29[^\n]", itemName[count]);

            printf("Enter rent per day: ");
            if (scanf("%f", &rent) != 1 || rent <= 0)
            {
                while (getchar() != '\n');
                printf("Invalid rent. Item not added.\n");
                break;
            }

            rentPerDay[count] = rent;
            strcpy(status[count], "Available");
            strcpy(customer[count], "-");
            count++;

            printf("Item added with S.No. %d.\n", count);
            break;

        case 2:
            if (count == 0)
            {
                printf("No items in the shop yet.\n");
                break;
            }

            printf("Enter S.No. of the item to rent: ");
            if (scanf("%d", &sno) != 1)
            {
                while (getchar() != '\n');
                printf("Invalid S.No.\n");
                break;
            }

            if (sno < 1 || sno > count)
            {
                printf("S.No. %d does not exist.\n", sno);
                break;
            }

            /* Modification 1: Prevent renting an already rented item */
            if (strcmp(status[sno - 1], "Rented") == 0)
            {
                printf("Item '%s' is already rented to %s.\n",
                       itemName[sno - 1], customer[sno - 1]);
                break;
            }

            printf("Enter customer name: ");
            scanf(" %29[^\n]", customer[sno - 1]);

            strcpy(status[sno - 1], "Rented");

            printf("Item '%s' rented to %s.\n",
                   itemName[sno - 1], customer[sno - 1]);
            break;

        case 3:
            if (count == 0)
            {
                printf("No items to display.\n");
                break;
            }

            /* Modification 2: Display customer name in View All */
            printf("\n%-6s %-30s %-12s %-10s %-30s\n",
                   "S.No.", "Item Name", "Rent/Day", "Status", "Customer");

            printf("----------------------------------------------------------------------------------------\n");

            for (i = 0; i < count; i++)
            {
                printf("%-6d %-30s %-12.2f %-10s %-30s\n",
                       i + 1, itemName[i], rentPerDay[i],
                       status[i], customer[i]);
            }
            break;

        case 4:
            printf("Thank you. Goodbye!\n");
            return 0;

        default:
            printf("Invalid choice. Please select 1-4.\n");
        }
    }
}
