#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_OPERATION_LENGTH 100
#define FIXED_PRICE 20.0  // Set a fixed price for all items

// Structure for Cart Item
typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} CartItem;

// Structure for Shopping Cart
typedef struct {
    CartItem* items;
    int size;
    int capacity;
} ShoppingCart;

// Structure for Operation History
typedef struct {
    char operation[MAX_OPERATION_LENGTH];
    char details[MAX_OPERATION_LENGTH];
} HistoryItem;

typedef struct {
    HistoryItem* history;
    int size;
    int capacity;
} History;

// Function Declarations
void initCart(ShoppingCart* cart, int capacity);
void addToCart(ShoppingCart* cart, const char* name, int quantity);
void viewCart(ShoppingCart* cart);
void removeFromCart(ShoppingCart* cart, const char* name);
void initHistory(History* history, int capacity);
void addHistory(History* history, const char* operation, const char* details);
void viewHistory(History* history);
void freeMemory(ShoppingCart* cart, History* history);
void clearInputBuffer();

// Main Function
int main() {
    int cartCapacity = 5;
    int historyCapacity = 10;

    // Initialize structures
    ShoppingCart cart;
    History history;
    
    initCart(&cart, cartCapacity);
    initHistory(&history, historyCapacity);

    int choice;
    char name[MAX_NAME_LENGTH];
    int quantity;

    while (1) {
        printf("\n--- Shopping Cart System ---\n");
        printf("1. Add to Cart\n");
        printf("2. View Cart\n");
        printf("3. Remove from Cart\n");
        printf("4. View Operation History\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer(); // Clear the newline character left by scanf

        switch (choice) {
            case 1:
                printf("Enter item name: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove trailing newline
                printf("Enter item quantity: ");
                scanf("%d", &quantity);
                clearInputBuffer(); // Clear the newline character left by scanf
                addToCart(&cart, name, quantity);
                addHistory(&history, "Add to Cart", name);
                break;
            case 2:
                viewCart(&cart);
                break;
            case 3:
                printf("Enter item name to remove: ");
                fgets(name, MAX_NAME_LENGTH, stdin);
                name[strcspn(name, "\n")] = 0; // Remove trailing newline
                removeFromCart(&cart, name);
                addHistory(&history, "Remove from Cart", name);
                break;
            case 4:
                viewHistory(&history);
                break;
            case 5:
                freeMemory(&cart, &history);
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}

// Function Definitions
void initCart(ShoppingCart* cart, int capacity) {
    cart->items = (CartItem*)malloc(sizeof(CartItem) * capacity);
    cart->size = 0;
    cart->capacity = capacity;
}

void addToCart(ShoppingCart* cart, const char* name, int quantity) {
    if (cart->size < cart->capacity) {
        strcpy(cart->items[cart->size].name, name);
        cart->items[cart->size].quantity = quantity;
        cart->size++;
    } else {
        printf("Cart is full!\n");
    }
}

void viewCart(ShoppingCart* cart) {
    if (cart->size == 0) {
        printf("Your shopping cart is empty.\n");
        return;
    }

    printf("\nShopping Cart:\n");
    for (int i = 0; i < cart->size; i++) {
        printf("%s - $%.2f x%d\n", cart->items[i].name, FIXED_PRICE, cart->items[i].quantity);
    }
    printf("\n");
}

void removeFromCart(ShoppingCart* cart, const char* name) {
    int index = -1;
    for (int i = 0; i < cart->size; i++) {
        if (strcmp(cart->items[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index != -1) {
        for (int i = index; i < cart->size - 1; i++) {
            cart->items[i] = cart->items[i + 1];
        }
        cart->size--;
        printf("%s has been removed from the cart.\n", name);
    } else {
        printf("Item not found in the cart.\n");
    }
}

void initHistory(History* history, int capacity) {
    history->history = (HistoryItem*)malloc(sizeof(HistoryItem) * capacity);
    history->size = 0;
    history->capacity = capacity;
}

void addHistory(History* history, const char* operation, const char* details) {
    if (history->size < history->capacity) {
        strcpy(history->history[history->size].operation, operation);
        strcpy(history->history[history->size].details, details);
        history->size++;
    } else {
        printf("History is full!\n");
    }
}

void viewHistory(History* history) {
    if (history->size == 0) {
        printf("No operations performed yet.\n");
        return;
    }

    printf("\nOperation History:\n");
    for (int i = 0; i < history->size; i++) {
        printf("%s: %s\n", history->history[i].operation, history->history[i].details);
    }
    printf("\n");
}

void freeMemory(ShoppingCart* cart, History* history) {
    free(cart->items);
    free(history->history);
}

void clearInputBuffer() {
    while (getchar() != '\n');
}
