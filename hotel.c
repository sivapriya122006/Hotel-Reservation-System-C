#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for Customer
struct Customer {
    int id;
    char name[50];
    char roomType[20];
    int days;
    float bill;
};

void addCustomer() {
    struct Customer c;
    FILE *fp = fopen("customers.dat", "ab");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }
    printf("\nEnter Customer ID: ");
    scanf("%d", &c.id);
    printf("Enter Name: ");
    scanf(" %[^\n]", c.name);
    printf("Enter Room Type (Single/Double/Deluxe): ");
    scanf("%s", c.roomType);
    printf("Enter No. of Days: ");
    scanf("%d", &c.days);

    // Simple Billing Logic
    if (strcmp(c.roomType, "Single") == 0) c.bill = c.days * 500;
    else if (strcmp(c.roomType, "Double") == 0) c.bill = c.days * 1000;
    else c.bill = c.days * 1500;

    fwrite(&c, sizeof(c), 1, fp);
    fclose(fp);
    printf("\n✅ Customer added successfully!\n");
}

void viewCustomers() {
    struct Customer c;
    FILE *fp = fopen("customers.dat", "rb");
    if (!fp) {
        printf("No records found!\n");
        return;
    }
    printf("\n--- Customer Records ---\n");
    while (fread(&c, sizeof(c), 1, fp)) {
        printf("ID: %d | Name: %s | Room: %s | Days: %d | Bill: %.2f\n",
               c.id, c.name, c.roomType, c.days, c.bill);
    }
    fclose(fp);
}

int main() {
    int choice;
    do {
        printf("\n===== Hotel Reservation System =====\n");
        printf("1. Add Customer\n");
        printf("2. View All Customers\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addCustomer(); break;
            case 2: viewCustomers(); break;
            case 3: printf("\nExiting... Goodbye!\n"); break;
            default: printf("\nInvalid choice! Try again.\n");
        }
    } while (choice != 3);

    return 0;
}
