#include <stdio.h>

void Addbook(int isbn, char btitle[50], int quantity, float price,
             int isbns[100], char title[100][50], float prices[100], int quantities[100]);
void Saleprocess(int isbn, int quantity, int isbns[100], int quantities[100]);
void report(int isbns[100], char title[100][50], float prices[100], int quantities[100]);

int main() {
    int isbns[100] = {111, 222, 333, 444, 0};
    char title[100][50] = {
        "Atomic Habits",
        "48 Laws of Power",
        "The Alchemist",
        "Rich Dad Poor Dad"
    };
    float prices[100] = {1500.0, 1200.0, 900.0, 1300.0};
    int quantities[100] = {10, 3, 8, 2};

    int option, isbn, quantity;
    float price;
    char btitle[50];

    do {
        printf("\nBOOKS INVENTORY \n");
        printf("1. Add New Book\n");
        printf("2. Process a Sale\n");
        printf("3. Generate Low-Stock Report\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);

        switch (option) {
            case 1: {
                printf("\nEnter the title of the book: ");
                getchar();
                fgets(btitle, 50, stdin);

                int i = 0;
                while (btitle[i] != '\0') {
                    if (btitle[i] == '\n') {
                        btitle[i] = '\0';
                        break;
                    }
                    i++;
                }

                printf("Enter ISBN: ");
                scanf("%d", &isbn);
                printf("Enter quantity: ");
                scanf("%d", &quantity);
                printf("Enter price: ");
                scanf("%f", &price);

                Addbook(isbn, btitle, quantity, price, isbns, title, prices, quantities);
                break;
            }

            case 2: {
                printf("\nEnter ISBN of the book sold: ");
                scanf("%d", &isbn);
                printf("Enter number of copies sold: ");
                scanf("%d", &quantity);
                Saleprocess(isbn, quantity, isbns, quantities);
                break;
            }

            case 3: {
                printf("\n========== LOW STOCK REPORT ==========\n");
                report(isbns, title, prices, quantities);
                break;
            }

            case 4:
                printf("\nExiting program... Goodbye!\n");
                break;

            default:
                printf("\nInvalid option. Try again.\n");
                break;
        }
    } while (option != 4);

    return 0;
}

void Addbook(int isbn, char btitle[50], int quantity, float price,
             int isbns[100], char title[100][50], float prices[100], int quantities[100]) {

    for (int i = 0; i < 100; i++) {
        if (isbns[i] == isbn) {
            printf("\nBook with ISBN %d already exists in the inventory.\n", isbn);
            return;
        }
    }

    for (int i = 0; i < 100; i++) {
        if (isbns[i] == 0) {
            isbns[i] = isbn;
            prices[i] = price;
            quantities[i] = quantity;

            int j = 0;
            while (btitle[j] != '\0') {
                title[i][j] = btitle[j];
                j++;
            }
            title[i][j] = '\0';

            printf("\nBook '%s' added successfully!\n", btitle);
            return;
        }
    }

    printf("\nInventory full! Cannot add more books.\n");
}

void Saleprocess(int isbn, int quantity, int isbns[100], int quantities[100]) {
    int found = 0;
    for (int i = 0; i < 100; i++) {
        if (isbns[i] == isbn) {
            found = 1;
            if (quantities[i] >= quantity) {
                quantities[i] -= quantity;
                printf("\nSale processed successfully. Remaining stock: %d\n", quantities[i]);
            } else {
                printf("\nNot enough stock! Only %d copies available.\n", quantities[i]);
            }
            break;
        }
    }
    if (!found) {
        printf("\nBook not found in inventory.\n");
    }
}

void report(int isbns[100], char title[100][50], float prices[100], int quantities[100]) {
    int lowStockFound = 0;
    for (int i = 0; i < 100; i++) {
        if (isbns[i] != 0 && quantities[i] < 5) {
            lowStockFound = 1;
            printf("\nBook Title: %s\n", title[i]);
            printf("ISBN: %d\n", isbns[i]);
            printf("Price: %.2f\n", prices[i]);
            printf("Quantity: %d\n", quantities[i]);
        }
    }

    if (!lowStockFound) {
        printf("No books with low stock (below 5) found.\n");
    }
}
