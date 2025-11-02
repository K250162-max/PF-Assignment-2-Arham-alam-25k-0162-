#include <stdio.h>
#include <string.h>

int codes[5] = {101, 102, 103, 104, 105};
int stock[5] = {20, 15, 10, 8, 12};
int price[5] = {100, 150, 200, 250, 300};

int cartCodes[20];
int cartQty[20];
int cartCount = 0;

char name[50];
long long cnic;

void customerInfo() {
    printf("\nEnter Customer Name: ");
    scanf("%s", name);
    printf("Enter CNIC Number: ");
    scanf("%lld", &cnic);
    printf("\nCustomer information saved.\n");
}

void displayInventory() {
    printf("\n--- AVAILABLE PRODUCTS ---\n");
    printf("Code\tStock\tPrice\n");
    for (int i = 0; i < 5; i++) {
        printf("%d\t%d\t%d\n", codes[i], stock[i], price[i]);
    }
}

void addToCart() {
    int code, qty, found = 0;
    printf("\nEnter Product Code: ");
    scanf("%d", &code);
    for (int i = 0; i < 5; i++) {
        if (codes[i] == code) {
            found = 1;
            printf("Enter Quantity: ");
            scanf("%d", &qty);
            if (qty <= 0) {
                printf("Invalid quantity.\n");
                return;
            }
            if (qty > stock[i]) {
                printf("Not enough stock! Available: %d\n", stock[i]);
                return;
            }
            stock[i] -= qty;
            cartCodes[cartCount] = code;
            cartQty[cartCount] = qty;
            cartCount++;
            printf("Added to cart successfully.\n");
            return;
        }
    }
    if (!found)
        printf("Invalid product code.\n");
}

float calculateBill() {
    float total = 0;
    for (int i = 0; i < cartCount; i++) {
        for (int j = 0; j < 5; j++) {
            if (cartCodes[i] == codes[j]) {
                total += price[j] * cartQty[i];
            }
        }
    }
    return total;
}

void showInvoice(float total, float finalTotal, int discountApplied) {
    printf("\n------ INVOICE ------\n");
    printf("Customer Name: %s\n", name);
    printf("CNIC: %lld\n", cnic);
    printf("---------------------\n");
    printf("Product\tQty\tPrice\tSubtotal\n");
    for (int i = 0; i < cartCount; i++) {
        for (int j = 0; j < 5; j++) {
            if (cartCodes[i] == codes[j]) {
                printf("%d\t%d\t%d\t%.2f\n", codes[j], cartQty[i], price[j], price[j] * cartQty[i]);
            }
        }
    }
    printf("---------------------\n");
    printf("Total (no discount): %.2f\n", total);
    if (discountApplied)
        printf("Promo Applied (Eid2025): 25%% OFF\n");
    printf("Final Bill: %.2f\n", finalTotal);
    printf("---------------------\n");
}

int main() {
    int choice;
    char ans;
    float total, finalTotal;
    int discountApplied;

    printf("===== SUPERMARKET MENU =====\n");

    while (1) {
        printf("\n1. Enter Customer Info");
        printf("\n2. Display Inventory");
        printf("\n3. Add Item to Cart");
        printf("\n4. Display Total Bill");
        printf("\n5. Show Invoice");
        printf("\n6. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
            customerInfo();
        else if (choice == 2)
            displayInventory();
        else if (choice == 3)
            addToCart();
        else if (choice == 4) {
            if (cartCount == 0) {
                printf("\nCart is empty. Add items first.\n");
                continue;
            }
            total = calculateBill();
            printf("\nDo you have promo code Eid2025? (Y/N): ");
            scanf(" %c", &ans);
            finalTotal = total;
            if (ans == 'Y' || ans == 'y') {
                finalTotal *= 0.75;
                printf("25%% discount applied.\n");
            }
            printf("\nTotal (no discount): %.2f\nFinal Bill: %.2f\n", total, finalTotal);
        }
        else if (choice == 5) {
            if (cartCount == 0) {
                printf("\nNo items in cart to show invoice.\n");
                continue;
            }
            total = calculateBill();
            finalTotal = total;
            discountApplied = 0;
            printf("\nDo you have promo code Eid2025? (Y/N): ");
            scanf(" %c", &ans);
            if (ans == 'Y' || ans == 'y') {
                finalTotal *= 0.75;
                discountApplied = 1;
            }
            showInvoice(total, finalTotal, discountApplied);
        }
        else if (choice == 6) {
            printf("\nExiting system... Goodbye!\n");
            break;
        }
        else
            printf("\nInvalid choice. Try again.\n");
    }

    return 0;
}

