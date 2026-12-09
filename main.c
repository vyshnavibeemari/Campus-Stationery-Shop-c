/*
 * Campus Stationery Shop Inventory & Billing System
 * ---------------------------------------
 * Beginner-friendly C project using structures, arrays, functions
 * and file handling.
 *
 * Features:
 *   - Add / view / search / update / delete products
 *   - Shopping cart and bill generation
 *   - Automatic stock update after billing
 *   - Low-stock alerts
 *   - Best-seller ranking (sorting)
 *   - Data saved to products.txt, bills appended to bills.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CART     50
#define NAME_LEN     50
#define LOW_STOCK    5                 /* alert when quantity <= this */
#define DATA_FILE    "products.txt"
#define BILL_FILE    "bills.txt"

/* ---------- Structures ---------- */

typedef struct {
    int   id;
    char  name[NAME_LEN];
    float price;
    int   quantity;                    /* units in stock */
    int   sold;                        /* total units sold (for best sellers) */
} Product;

typedef struct {
    int productIndex;                  /* position in products[] */
    int quantity;
} CartItem;

/* ---------- Global data ---------- */

Product products[MAX_PRODUCTS];
int productCount = 0;

CartItem cart[MAX_CART];
int cartCount = 0;

/* ---------- Input helpers ---------- */

int readInt(const char *prompt) {
    char line[100];
    int value;
    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) exit(0);   /* end of input */
        if (sscanf(line, "%d", &value) == 1) return value;
        printf("Invalid number. Try again.\n");
    }
}

float readFloat(const char *prompt) {
    char line[100];
    float value;
    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) exit(0);
        if (sscanf(line, "%f", &value) == 1) return value;
        printf("Invalid number. Try again.\n");
    }
}

void readString(const char *prompt, char *dest, int size) {
    printf("%s", prompt);
    if (fgets(dest, size, stdin) == NULL) exit(0);
    dest[strcspn(dest, "\n")] = '\0';                            /* remove newline */
}

/* ---------- File handling ---------- */

/* File format, one product per line:  id|name|price|quantity|sold */
void loadProducts(void) {
    FILE *fp = fopen(DATA_FILE, "r");
    if (fp == NULL) return;                                      /* first run: no file yet */

    char line[200];
    productCount = 0;
    while (productCount < MAX_PRODUCTS && fgets(line, sizeof(line), fp)) {
        Product p;
        char *token = strtok(line, "|");
        if (!token) continue;
        p.id = atoi(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        strncpy(p.name, token, NAME_LEN - 1);
        p.name[NAME_LEN - 1] = '\0';

        token = strtok(NULL, "|");
        if (!token) continue;
        p.price = (float)atof(token);

        token = strtok(NULL, "|");
        if (!token) continue;
        p.quantity = atoi(token);

        token = strtok(NULL, "|\n");
        p.sold = token ? atoi(token) : 0;

        products[productCount++] = p;
    }
    fclose(fp);
}

void saveProducts(void) {
    FILE *fp = fopen(DATA_FILE, "w");
    if (fp == NULL) {
        printf("Error: could not save to %s\n", DATA_FILE);
        return;
    }
    for (int i = 0; i < productCount; i++) {
        fprintf(fp, "%d|%s|%.2f|%d|%d\n", products[i].id, products[i].name,
                products[i].price, products[i].quantity, products[i].sold);
    }
    fclose(fp);
}

/* ---------- Product helpers ---------- */

/* Returns index of product with this id, or -1 if not found */
int findById(int id) {
    for (int i = 0; i < productCount; i++)
        if (products[i].id == id) return i;
    return -1;
}

void printHeader(void) {
    printf("\n%-5s %-25s %10s %8s %8s\n", "ID", "Name", "Price", "Stock", "Sold");
    printf("-------------------------------------------------------------\n");
}

void printProduct(const Product *p) {
    printf("%-5d %-25s %10.2f %8d %8d\n", p->id, p->name, p->price, p->quantity, p->sold);
}

/* ---------- Product management ---------- */

void addProduct(void) {
    if (productCount >= MAX_PRODUCTS) {
        printf("Inventory is full!\n");
        return;
    }
    Product p;
    p.id = readInt("Enter product ID: ");
    if (findById(p.id) != -1) {
        printf("A product with this ID already exists.\n");
        return;
    }
    readString("Enter product name: ", p.name, NAME_LEN);
    if (strchr(p.name, '|') != NULL || p.name[0] == '\0') {
        printf("Invalid name (cannot be empty or contain '|').\n");
        return;
    }
    p.price = readFloat("Enter price: ");
    p.quantity = readInt("Enter quantity: ");
    if (p.price < 0 || p.quantity < 0) {
        printf("Price and quantity cannot be negative.\n");
        return;
    }
    p.sold = 0;

    products[productCount++] = p;
    saveProducts();
    printf("Product added successfully!\n");
}

void viewProducts(void) {
    if (productCount == 0) {
        printf("\nNo products in inventory.\n");
        return;
    }
    printHeader();
    for (int i = 0; i < productCount; i++) {
        printProduct(&products[i]);
        if (products[i].quantity <= LOW_STOCK) printf("      ^ LOW STOCK!\n");
    }
}

void searchProduct(void) {
    char key[NAME_LEN];
    readString("Enter name to search: ", key, NAME_LEN);

    int found = 0;
    for (int i = 0; i < productCount; i++) {
        if (strstr(products[i].name, key) != NULL) {            /* substring match */
            if (!found) printHeader();
            printProduct(&products[i]);
            found = 1;
        }
    }
    if (!found) printf("No matching product found.\n");
}

void updateProduct(void) {
    int idx = findById(readInt("Enter product ID to update: "));
    if (idx == -1) {
        printf("Product not found.\n");
        return;
    }
    printf("Updating '%s' (enter -1 to keep a value)\n", products[idx].name);

    float newPrice = readFloat("New price (-1 to keep): ");
    int newQty = readInt("New stock quantity (-1 to keep): ");

    if (newPrice >= 0) products[idx].price = newPrice;
    if (newQty >= 0)   products[idx].quantity = newQty;

    saveProducts();
    printf("Product updated.\n");
}

void deleteProduct(void) {
    int idx = findById(readInt("Enter product ID to delete: "));
    if (idx == -1) {
        printf("Product not found.\n");
        return;
    }
    for (int i = idx; i < productCount - 1; i++)                 /* shift items left */
        products[i] = products[i + 1];
    productCount--;
    cartCount = 0;                                               /* indexes changed: clear cart */
    saveProducts();
    printf("Product deleted.\n");
}

/* ---------- Low-stock alert ---------- */

void showLowStock(void) {
    int found = 0;
    for (int i = 0; i < productCount; i++) {
        if (products[i].quantity <= LOW_STOCK) {
            if (!found) {
                printf("\n*** LOW STOCK ALERT (quantity <= %d) ***", LOW_STOCK);
                printHeader();
            }
            printProduct(&products[i]);
            found = 1;
        }
    }
    if (!found) printf("\nAll products have sufficient stock.\n");
}

/* ---------- Best sellers (sorting) ---------- */

void showBestSellers(void) {
    if (productCount == 0) {
        printf("\nNo products available.\n");
        return;
    }
    /* Sort a copy so the original order stays unchanged (bubble sort) */
    Product sorted[MAX_PRODUCTS];
    for (int i = 0; i < productCount; i++) sorted[i] = products[i];

    for (int i = 0; i < productCount - 1; i++) {
        for (int j = 0; j < productCount - i - 1; j++) {
            if (sorted[j].sold < sorted[j + 1].sold) {
                Product temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printf("\n=== BEST SELLERS ===\n");
    printf("%-5s %-5s %-25s %8s\n", "Rank", "ID", "Name", "Sold");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < productCount; i++)
        printf("%-5d %-5d %-25s %8d\n", i + 1, sorted[i].id, sorted[i].name, sorted[i].sold);
}

/* ---------- Shopping cart ---------- */

void addToCart(void) {
    if (cartCount >= MAX_CART) {
        printf("Cart is full!\n");
        return;
    }
    int idx = findById(readInt("Enter product ID: "));
    if (idx == -1) {
        printf("Product not found.\n");
        return;
    }
    int qty = readInt("Enter quantity: ");
    if (qty <= 0) {
        printf("Quantity must be at least 1.\n");
        return;
    }

    /* How many of this product are already in the cart? */
    int inCart = 0, cartPos = -1;
    for (int i = 0; i < cartCount; i++) {
        if (cart[i].productIndex == idx) {
            inCart = cart[i].quantity;
            cartPos = i;
        }
    }
    if (qty + inCart > products[idx].quantity) {
        printf("Not enough stock! Available: %d (already in cart: %d)\n",
               products[idx].quantity, inCart);
        return;
    }

    if (cartPos != -1) {
        cart[cartPos].quantity += qty;                           /* update existing line */
    } else {
        cart[cartCount].productIndex = idx;
        cart[cartCount].quantity = qty;
        cartCount++;
    }
    printf("Added %d x %s to cart.\n", qty, products[idx].name);
}

float cartTotal(void) {
    float total = 0;
    for (int i = 0; i < cartCount; i++)
        total += products[cart[i].productIndex].price * cart[i].quantity;
    return total;
}

void viewCart(void) {
    if (cartCount == 0) {
        printf("\nCart is empty.\n");
        return;
    }
    printf("\n%-25s %8s %10s %10s\n", "Item", "Qty", "Price", "Subtotal");
    printf("-------------------------------------------------------\n");
    for (int i = 0; i < cartCount; i++) {
        Product *p = &products[cart[i].productIndex];
        printf("%-25s %8d %10.2f %10.2f\n", p->name, cart[i].quantity,
               p->price, p->price * cart[i].quantity);
    }
    printf("-------------------------------------------------------\n");
    printf("%-25s %30.2f\n", "TOTAL", cartTotal());
}

void removeFromCart(void) {
    int idx = findById(readInt("Enter product ID to remove from cart: "));
    for (int i = 0; i < cartCount; i++) {
        if (idx != -1 && cart[i].productIndex == idx) {
            for (int j = i; j < cartCount - 1; j++) cart[j] = cart[j + 1];
            cartCount--;
            printf("Item removed from cart.\n");
            return;
        }
    }
    printf("That product is not in the cart.\n");
}

/* Prints the bill to a stream (screen or file) */
void printBill(FILE *out, int billNo) {
    float total = cartTotal();
    fprintf(out, "\n=========================================================\n");
    fprintf(out, "                      BILL #%d\n", billNo);
    fprintf(out, "=========================================================\n");
    fprintf(out, "%-25s %8s %10s %10s\n", "Item", "Qty", "Price", "Subtotal");
    fprintf(out, "---------------------------------------------------------\n");
    for (int i = 0; i < cartCount; i++) {
        Product *p = &products[cart[i].productIndex];
        fprintf(out, "%-25s %8d %10.2f %10.2f\n", p->name, cart[i].quantity,
                p->price, p->price * cart[i].quantity);
    }
    fprintf(out, "---------------------------------------------------------\n");
    fprintf(out, "%-25s %31.2f\n", "GRAND TOTAL", total);
    fprintf(out, "=========================================================\n");
    fprintf(out, "              Thank you for shopping with us!\n");
}

/* Counts existing bills so each bill gets a new number */
int nextBillNumber(void) {
    FILE *fp = fopen(BILL_FILE, "r");
    int count = 0;
    char line[200];
    if (fp == NULL) return 1;
    while (fgets(line, sizeof(line), fp))
        if (strstr(line, "BILL #") != NULL) count++;
    fclose(fp);
    return count + 1;
}

void checkout(void) {
    if (cartCount == 0) {
        printf("\nCart is empty. Nothing to bill.\n");
        return;
    }
    int billNo = nextBillNumber();

    printBill(stdout, billNo);                                   /* show on screen */

    FILE *fp = fopen(BILL_FILE, "a");                            /* save to file */
    if (fp != NULL) {
        printBill(fp, billNo);
        fclose(fp);
    }

    /* Automatic stock update */
    for (int i = 0; i < cartCount; i++) {
        Product *p = &products[cart[i].productIndex];
        p->quantity -= cart[i].quantity;
        p->sold     += cart[i].quantity;
        if (p->quantity <= LOW_STOCK)
            printf("ALERT: '%s' is low on stock (%d left)!\n", p->name, p->quantity);
    }

    cartCount = 0;                                               /* empty the cart */
    saveProducts();
    printf("\nBill saved to %s. Stock updated.\n", BILL_FILE);
}

void billingMenu(void) {
    int choice;
    do {
        printf("\n--- BILLING / CART ---\n");
        printf("1. View products\n2. Add item to cart\n3. View cart\n");
        printf("4. Remove item from cart\n5. Checkout (generate bill)\n6. Back\n");
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: viewProducts();   break;
            case 2: addToCart();      break;
            case 3: viewCart();       break;
            case 4: removeFromCart(); break;
            case 5: checkout();       break;
            case 6: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
}

/* ---------- Main menu ---------- */

int main(void) {
    int choice;
    loadProducts();

    do {
        printf("\n=========================================\n");
        printf("  CAMPUS STATIONERY SHOP\n");
        printf("  Inventory & Billing System\n");
        printf("=========================================\n");
        printf("1. Add product\n");
        printf("2. View all products\n");
        printf("3. Search product\n");
        printf("4. Update product\n");
        printf("5. Delete product\n");
        printf("6. Billing / Shopping cart\n");
        printf("7. Low-stock alerts\n");
        printf("8. Best sellers\n");
        printf("9. Exit\n");
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: addProduct();      break;
            case 2: viewProducts();    break;
            case 3: searchProduct();   break;
            case 4: updateProduct();   break;
            case 5: deleteProduct();   break;
            case 6: billingMenu();     break;
            case 7: showLowStock();    break;
            case 8: showBestSellers(); break;
            case 9: saveProducts(); printf("Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 9);

    return 0;
}
