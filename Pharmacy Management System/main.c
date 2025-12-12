#include <stdio.h>
#include <string.h>

#define MAX 100   // Maximum number of medicines this pharmacy can store

struct Medicine {
    char name[50];
    float price;
    int stock;
};

struct Medicine store[MAX];
int count = 0;    // Total medicines stored

void addMedicine() {
    if (count >= MAX) {
        printf("Store is full. Cannot add more medicines.\n");
        return;
    }

    printf("\nEnter Medicine Name: ");
    scanf(" %[^\n]", store[count].name);

    printf("Enter Price: ");
    scanf("%f", &store[count].price);

    printf("Enter Stock Quantity: ");
    scanf("%d", &store[count].stock);

    count++;

    printf("\nMedicine added successfully!\n");
}

void showMedicines() {
    if (count == 0) {
        printf("\nNo medicines available.\n");
        return;
    }

    printf("\n===== Medicine List =====\n");
    printf("ID   Name                     Price     Stock\n");
    printf("-----------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%d    %-20s   %.2f     %d\n", 
               i+1, store[i].name, store[i].price, store[i].stock);
    }
}

void sellMedicine() {
    int id, qty;

    if (count == 0) {
        printf("\nNo medicines available to sell.\n");
        return;
    }

    showMedicines();

    printf("\nEnter Medicine ID to sell: ");
    scanf("%d", &id);

    if (id < 1 || id > count) {
        printf("Invalid Medicine ID!\n");
        return;
    }

    id = id - 1;  // Convert to index

    printf("Enter Quantity: ");
    scanf("%d", &qty);

    if (qty > store[id].stock) {
        printf("Not enough stock! Available: %d\n", store[id].stock);
        return;
    }

    float total = qty * store[id].price;
    store[id].stock -= qty;

    printf("\n===== Bill =====\n");
    printf("Medicine: %s\n", store[id].name);
    printf("Quantity: %d\n", qty);
    printf("Total Price: %.2f Taka\n", total);
    printf("=================\n");
}

void updateStock() {
    int id, qty;

    if (count == 0) {
        printf("\nNo medicines available.\n");
        return;
    }

    showMedicines();

    printf("\nEnter Medicine ID to update: ");
    scanf("%d", &id);

    if (id < 1 || id > count) {
        printf("Invalid Medicine ID!\n");
        return;
    }

    id = id - 1;

    printf("Enter quantity to add: ");
    scanf("%d", &qty);

    store[id].stock += qty;

    printf("Stock updated successfully! New Stock: %d\n", store[id].stock);
}

int main() {
    int choice;

    while (1) {
        printf("\n||||||| Pharmacy Management System |||||||\n");
        printf("1. Add Medicine\n");
        printf("2. Show Medicine List\n");
        printf("3. Sell Medicine\n");
        printf("4. Update Stock\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMedicine();
                break;
            case 2:
                showMedicines();
                break;
            case 3:
                sellMedicine();
                break;
            case 4:
                updateStock();
                break;
            case 5:
                printf("Exiting Program...\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
