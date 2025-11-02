#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount);
void processSale(int isbns[], int quantities[], int bookCount);
void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount);
int findBookIndex(int isbns[], int bookCount, int isbn);

int main() {
    int isbns[MAX_BOOKS];
    char titles[MAX_BOOKS][50];
    float prices[MAX_BOOKS];
    int quantities[MAX_BOOKS];
    int bookCount = 0;
    int choice;

    do {
        printf("\n=== Liberty Books Inventory System ===\n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addNewBook(isbns, titles, prices, quantities, &bookCount);
                break;
            case 2:
                processSale(isbns, quantities, bookCount);
                break;
            case 3:
                generateLowStockReport(isbns, titles, prices, quantities, bookCount);
                break;
            case 4:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 4);

    return 0;
}

int findBookIndex(int isbns[], int bookCount, int isbn) {
    for(int i = 0; i < bookCount; i++) {
        if(isbns[i] == isbn)
            return i;
    }
    return -1;
}

void addNewBook(int isbns[], char titles[][50], float prices[], int quantities[], int *bookCount) {
    if(*bookCount >= MAX_BOOKS) {
        printf("Inventory full! Cannot add more books.\n");
        return;
    }

    int isbn;
    printf("Enter ISBN: ");
    scanf("%d", &isbn);

    if(findBookIndex(isbns, *bookCount, isbn) != -1) {
        printf("Duplicate ISBN! Book already exists.\n");
        return;
    }

    isbns[*bookCount] = isbn;
    printf("Enter title: ");
    getchar();
    fgets(titles[*bookCount], 50, stdin);
    titles[*bookCount][strcspn(titles[*bookCount], "\n")] = '\0';
    printf("Enter price: ");
    scanf("%f", &prices[*bookCount]);
    printf("Enter quantity: ");
    scanf("%d", &quantities[*bookCount]);
    (*bookCount)++;
    printf("Book added successfully!\n");
}

void processSale(int isbns[], int quantities[], int bookCount) {
    int isbn, qtySold;
    printf("Enter ISBN of the book sold: ");
    scanf("%d", &isbn);
    int index = findBookIndex(isbns, bookCount, isbn);
    if(index == -1) {
        printf("Book not found!\n");
        return;
    }
    printf("Enter number of copies sold: ");
    scanf("%d", &qtySold);
    if(qtySold > quantities[index]) {
        printf("Out of stock! Only %d copies available.\n", quantities[index]);
    } else {
        quantities[index] -= qtySold;
        printf("Sale processed. Remaining stock: %d\n", quantities[index]);
    }
}

void generateLowStockReport(int isbns[], char titles[][50], float prices[], int quantities[], int bookCount) {
    printf("\n=== Low Stock Report (Qty < 5) ===\n");
    int found = 0;
    for(int i = 0; i < bookCount; i++) {
        if(quantities[i] < 5) {
            printf("ISBN: %d | Title: %s | Price: %.2f | Quantity: %d\n",
                   isbns[i], titles[i], prices[i], quantities[i]);
            found = 1;
        }
    }
    if(!found) {
        printf("No books with low stock.\n");
    }
}

