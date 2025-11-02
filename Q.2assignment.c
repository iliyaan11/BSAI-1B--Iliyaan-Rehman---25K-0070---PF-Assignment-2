#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100

void getCustomer(char name[], char cnic[]);
void displayInventory(int codes[], char names[][30], int qty[], float price[], int count);
void addToCart(int codes[], char names[][30], int qty[], float price[], int count,
               int cartCode[], int cartQty[], float cartPrice[], int *cartCount);
void updateInventory(int codes[], int qty[], int cartCode[], int cartQty[], int cartCount, int count);
float totalBill(float cartPrice[], int cartQty[], int cartCount);
void showInvoice(char name[], char cnic[], int cartCode[], int cartQty[], float cartPrice[], int cartCount, float total, int discountApplied);

int findItem(int codes[], int count, int code) {
    int i;
    for (i = 0; i < count; i++) {
        if (codes[i] == code) return i;
    }
    return -1;
}

void getCustomer(char name[], char cnic[]) {
    printf("Enter Customer Name: ");
    fgets(name, 50, stdin);
    name[strcspn(name, "\n")] = '\0';

    printf("Enter CNIC: ");
    fgets(cnic, 20, stdin);
    cnic[strcspn(cnic, "\n")] = '\0';
}

void displayInventory(int codes[], char names[][30], int qty[], float price[], int count) {
    int i;
    printf("\n================ INVENTORY ================\n");
    printf("%-10s %-15s %-10s %-10s\n", "Code", "Product", "Qty", "Price");
    printf("--------------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%-10d %-15s %-10d %-10.2f\n", codes[i], names[i], qty[i], price[i]);
    }
    printf("--------------------------------------------\n");
}

void addToCart(int codes[], char names[][30], int qty[], float price[], int count,
               int cartCode[], int cartQty[], float cartPrice[], int *cartCount) {
    int code, q, index;
    printf("Enter product code to add: ");
    scanf("%d", &code);
    getchar();

    index = findItem(codes, count, code);
    if (index == -1) {
        printf("Invalid code.\n");
        return;
    }

    printf("Enter quantity: ");
    scanf("%d", &q);
    getchar();

    if (q <= 0) {
        printf("Invalid quantity.\n");
        return;
    }

    if (q > qty[index]) {
        printf("Not enough stock! Available: %d\n", qty[index]);
        return;
    }

    cartCode[*cartCount] = code;
    cartQty[*cartCount] = q;
    cartPrice[*cartCount] = price[index];
    (*cartCount)++;

    printf("%d units of %s added to cart.\n", q, names[index]);
}

void updateInventory(int codes[], int qty[], int cartCode[], int cartQty[], int cartCount, int count) {
    int i, j;
    for (i = 0; i < cartCount; i++) {
        int idx = findItem(codes, count, cartCode[i]);
        if (idx != -1) {
            qty[idx] -= cartQty[i];
        }
    }
}

float totalBill(float cartPrice[], int cartQty[], int cartCount) {
    float total = 0;
    int i;
    for (i = 0; i < cartCount; i++) {
        total += cartPrice[i] * cartQty[i];
    }
    return total;
}

void showInvoice(char name[], char cnic[], int cartCode[], int cartQty[], float cartPrice[], int cartCount, float total, int discountApplied) {
    int i;
    printf("\n============= INVOICE =============\n");
    printf("Customer Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    printf("----------------------------------\n");
    printf("%-10s %-10s %-10s\n", "Code", "Qty", "Price");
    for (i = 0; i < cartCount; i++) {
        printf("%-10d %-10d %-10.2f\n", cartCode[i], cartQty[i], cartPrice[i]);
    }
    printf("----------------------------------\n");
    if (discountApplied)
        printf("Discount (25%% Applied): -%.2f\n", total * 0.25);
    printf("Total Bill: %.2f\n", total);
    printf("==================================\n");
}

int main() {
    int codes[MAX_ITEMS] = {101, 102, 103, 104};
    char names[MAX_ITEMS][30] = {"Bread", "Milk", "Sugar", "Eggs"};
    int qty[MAX_ITEMS] = {50, 30, 25, 60};
    float price[MAX_ITEMS] = {100.0, 150.0, 80.0, 200.0};
    int count = 4;

    int cartCode[MAX_ITEMS];
    int cartQty[MAX_ITEMS];
    float cartPrice[MAX_ITEMS];
    int cartCount = 0;

    char customerName[50], customerCNIC[20];
    int choice;
    float total;
    int discountApplied = 0;

    do {
        printf("\n=== Supermarket Menu ===\n");
        printf("1. Enter Customer Info\n");
        printf("2. Display Inventory\n");
        printf("3. Add Item to Cart\n");
        printf("4. Update Inventory\n");
        printf("5. Display Total Bill\n");
        printf("6. Show Invoice\n");
        printf("7. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1:
                getCustomer(customerName, customerCNIC);
                break;
            case 2:
                displayInventory(codes, names, qty, price, count);
                break;
            case 3:
                addToCart(codes, names, qty, price, count, cartCode, cartQty, cartPrice, &cartCount);
                break;
            case 4:
                updateInventory(codes, qty, cartCode, cartQty, cartCount, count);
                printf("Inventory updated.\n");
                break;
            case 5:
                total = totalBill(cartPrice, cartQty, cartCount);
                printf("Total Bill (without discount): %.2f\n", total);
                printf("Do you have a promocode? (yes/no): ");
                char ans[5];
                fgets(ans, 5, stdin);
                ans[strcspn(ans, "\n")] = '\0';
                if (strcmp(ans, "yes") == 0) {
                    char promo[20];
                    printf("Enter promocode: ");
                    fgets(promo, 20, stdin);
                    promo[strcspn(promo, "\n")] = '\0';
                    if (strcmp(promo, "Eid2025") == 0) {
                        total *= 0.75;
                        discountApplied = 1;
                        printf("Promo applied! 25%% discount given.\n");
                    } else {
                        printf("Invalid promocode.\n");
                    }
                }
                break;
            case 6:
                showInvoice(customerName, customerCNIC, cartCode, cartQty, cartPrice, cartCount, total, discountApplied);
                break;
            case 7:
                printf("Exiting system...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 7);

    return 0;
}

