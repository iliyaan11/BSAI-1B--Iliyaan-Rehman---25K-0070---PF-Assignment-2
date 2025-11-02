#include <stdio.h>
#include <string.h>

#define MAX 100
#define NAME_LEN 50

int findBook(int ids[], int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (ids[i] == id)
            return i;
    }
    return -1;
}

void addBook(int ids[], char names[][NAME_LEN], float prices[], int stock[], int *count) {
    if (*count >= MAX) {
        printf("Inventory full.\n");
        return;
    }

    int id;
    printf("Enter ISBN: ");
    scanf("%d", &id);
    getchar();

    if (findBook(ids, *count, id) != -1) {
        printf("Book already exists.\n");
        return;
    }

    ids[*count] = id;
    printf("Enter Title: ");
    fgets(names[*count], NAME_LEN, stdin);
    names[*count][strcspn(names[*count], "\n")] = '\0';

    printf("Enter Price: ");
    scanf("%f", &prices[*count]);
    printf("Enter Quantity: ");
    scanf("%d", &stock[*count]);

    (*count)++;
    printf("Book added.\n");
}

void sellBook(int ids[], char names[][NAME_LEN], float prices[], int stock[], int count) {
    if (count == 0) {
        printf("No books in store.\n");
        return;
    }

    int id, qty;
    printf("Enter ISBN: ");
    scanf("%d", &id);

    int idx = findBook(ids, count, id);
    if (idx == -1) {
        printf("Book not found.\n");
        return;
    }

    printf("Enter quantity sold: ");
    scanf("%d", &qty);

    if (qty <= 0) {
        printf("Invalid amount.\n");
        return;
    }

    if (stock[idx] < qty) {
        printf("Not enough stock. Only %d left.\n", stock[idx]);
        return;
    }

    stock[idx] -= qty;
    printf("Sale done. Remaining: %d\n", stock[idx]);
}

void lowStock(int ids[], char names[][NAME_LEN], float prices[], int stock[], int count) {
    if (count == 0) {
        printf("No books in store.\n");
        return;
    }

    int found = 0;
    int i;
    printf("\n--- Low Stock (Less than 5) ---\n");
    for (i = 0; i < count; i++) {
        if (stock[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Stock: %d\n",
                   ids[i], names[i], prices[i], stock[i]);
            found = 1;
        }
    }
    if (!found)
        printf("All good. No low stock.\n");
}

int main() {
    int ids[MAX];
    char names[MAX][NAME_LEN];
    float prices[MAX];
    int stock[MAX];
    int count = 0;
    int choice;

    do {
        printf("\n=== Liberty Books ===\n");
        printf("1. Add Book\n");
        printf("2. Sell Book\n");
        printf("3. Low Stock Report\n");
        printf("4. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                addBook(ids, names, prices, stock, &count);
                break;
            case 2:
                sellBook(ids, names, prices, stock, count);
                break;
            case 3:
                lowStock(ids, names, prices, stock, count);
                break;
            case 4:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid option.\n");
        }
    } while (choice != 4);

    return 0;
}

