
#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    int itemId;
    char name[35];
    char category[20];
    int stock;
    int reorderLevel;
    float price;
} InventoryItem;

InventoryItem items[MAX_ITEMS];
int count = 0;

int findById(int id) {
    for (int i = 0; i < count; i++) {
        if (items[i].itemId == id)
            return i;
    }
    return -1;
}

int findByName(char name[]) {
    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].name, name) == 0)
            return i;
    }
    return -1;
}

void addItem() {
    if (count >= MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }

    InventoryItem item;

    printf("Enter Item ID: ");
    scanf("%d", &item.itemId);

    if (findById(item.itemId) != -1) {
        printf("Duplicate Item ID! Cannot add.\n");
        return;
    }

    printf("Enter Item Name: ");
    scanf(" %34[^\n]", item.name);

    if (findByName(item.name) != -1) {
        printf("Item name already exists!\n");
        return;
    }

    printf("Enter Category: ");
    scanf(" %19[^\n]", item.category);

    printf("Enter Stock: ");
    scanf("%d", &item.stock);

    printf("Enter Reorder Level: ");
    scanf("%d", &item.reorderLevel);

    printf("Enter Price: ");
    scanf("%f", &item.price);

    if (item.stock < 0 || item.reorderLevel < 0 || item.price < 0) {
        printf("Invalid values! Stock, reorder level and price cannot be negative.\n");
        return;
    }

    items[count++] = item;
    printf("Item added successfully!\n");
}

void displayItems() {
    if (count == 0) {
        printf("No items available.\n");
        return;
    }

    printf("\n%-8s %-20s %-15s %-8s %-12s %-10s\n",
           "ID", "Name", "Category", "Stock", "Reorder", "Price");

    for (int i = 0; i < count; i++) {
        printf("%-8d %-20s %-15s %-8d %-12d %.2f\n",
               items[i].itemId,
               items[i].name,
               items[i].category,
               items[i].stock,
               items[i].reorderLevel,
               items[i].price);
    }
}

void sellStock() {
    int choice, id, index, quantity;
    char name[35];

    printf("Find item by 1.ID 2.Name: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter Item ID: ");
        scanf("%d", &id);
        index = findById(id);
    } else if (choice == 2) {
        printf("Enter Item Name: ");
        scanf(" %34[^\n]", name);
        index = findByName(name);
    } else {
        printf("Invalid choice!\n");
        return;
    }

    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    printf("Available stock: %d\n", items[index].stock);
    printf("Enter quantity to sell: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("Invalid quantity!\n");
    } else if (quantity > items[index].stock) {
        printf("Insufficient stock! Sale cancelled.\n");
    } else {
        items[index].stock -= quantity;
        printf("Stock issued successfully!\n");
        printf("Remaining stock: %d\n", items[index].stock);
    }
}

void restock() {
    int choice, id, index, quantity;
    char name[35];

    printf("Find item by 1.ID 2.Name: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter Item ID: ");
        scanf("%d", &id);
        index = findById(id);
    } else if (choice == 2) {
        printf("Enter Item Name: ");
        scanf(" %34[^\n]", name);
        index = findByName(name);
    } else {
        printf("Invalid choice!\n");
        return;
    }

    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    printf("Enter quantity to restock: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("Invalid quantity!\n");
    } else if (quantity > 2147483647 - items[index].stock) {
        printf("Quantity exceeds allowed stock limit!\n");
    } else {
        items[index].stock += quantity;
        printf("Stock restocked successfully!\n");
        printf("Current stock: %d\n", items[index].stock);
    }
}

void reorderReport() {
    int found = 0;

    printf("\n===== REORDER REPORT =====\n");
    printf("%-8s %-20s %-10s %-15s\n",
           "ID", "Name", "Stock", "Suggested Qty");

    for (int i = 0; i < count; i++) {
        if (items[i].stock <= items[i].reorderLevel) {
            int suggested = items[i].reorderLevel * 2 - items[i].stock;

            printf("%-8d %-20s %-10d %-15d\n",
                   items[i].itemId,
                   items[i].name,
                   items[i].stock,
                   suggested);

            found = 1;
        }
    }

    if (!found)
        printf("No items need restocking.\n");
}

void inventoryValuation() {
    double total = 0;

    for (int i = 0; i < count; i++) {
        total += (double)items[i].stock * items[i].price;
    }

    printf("\nTotal Inventory Valuation: Rs. %.2f\n", total);
}

int main() {
    int choice;

    do {
        printf("\n===== INVENTORY STOCK MANAGEMENT =====\n");
        printf("1. Add Item\n");
        printf("2. Display All Items\n");
        printf("3. Sell / Issue Stock\n");
        printf("4. Restock Item\n");
        printf("5. Reorder Alert Report\n");
        printf("6. Total Inventory Valuation\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                addItem();
                break;
            case 2:
                displayItems();
                break;
            case 3:
                sellStock();
                break;
            case 4:
                restock();
                break;
            case 5:
                reorderReport();
                break;
            case 6:
                inventoryValuation();
                break;
            case 7:
                printf("Thank you for using Inventory System!\n");
                break;
            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
