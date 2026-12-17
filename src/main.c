#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "product.h"
#include "cashier.h"
#include "utils.h"

int main() {
    
    struct Product productList[MAX_SIZE];

    // list_product(counts, productList);
    int num_products = load_product(productList, MAX_SIZE);

    if (num_products < 0) {
        printf("Error!");
        return 1;
    }

    int done = 0;


    struct CartItem cartList[MAX_NUM];
    int counter = 0;

    while (done == 0) {
        if (counter >= MAX_NUM) {
            printf("\nCart is full (Max %d items reached).\n", MAX_NUM);
            break;
        }


        // finding the products
        char input[50]; 
        
        if (! get_input("\nEnter Product Code: ", input, sizeof(input))) { return 1; }
        input[0] = toupper((unsigned char)input[0]); // uppercase
        
        struct Product *item = search_product(productList, num_products, input); // assign item with the address of the product
        
        if (item == NULL) {
            printf("Not found!\n");
            continue;
        }


        // enter the quantity
        char qtyBuffer[50];
        int quantity;
        char extra;
        int cancelled = 0;

        while (1) {
            if (!get_input("Enter Quantity (1-100, or press Enter to cancel item): ", qtyBuffer, sizeof(qtyBuffer))) { return 1; }
            
            // cancel by the user entering Enter without anything
            if (qtyBuffer[0] == '\0') {
                printf("Item cancelled.\n");
                cancelled = 1;
                break; // Exits the inner quantity loop
            }

            // exit the loop for valid quantity
            if (sscanf(qtyBuffer, "%d %c", &quantity, &extra) == 1 && quantity >= 1 && quantity <= 100) {
                break;
            } 
            
            // Invalid input
            printf("Invalid quantity! Enter a quantity number (1-100) or press Enter to cancel.\n");
            
        }

        if (cancelled) { continue; }

        //calculating the total price for each product
        float total_product_price = item->price * quantity;

        // Copy code
        strncpy(cartList[counter].code, item->code, sizeof(cartList[counter].code) - 1);
        cartList[counter].code[sizeof(cartList[counter].code) - 1] = '\0';

        // Copy name
        strncpy(cartList[counter].name, item->name, sizeof(cartList[counter].name)  - 1);
        cartList[counter].name[sizeof(cartList[counter].name) - 1] = '\0';

        // Copy the unit price
        cartList[counter].unit_price = item->price;

        // Copy the total price
        cartList[counter].total_product_price = total_product_price;

        // Copy the quantity
        cartList[counter].quantity = quantity;

        counter++;
        
        // asking again
        char buffer[50];
        if (!get_input("\nEnter a new product? (y / n): ", buffer, sizeof(buffer))) { return 1; }
        buffer[0] = toupper((unsigned char)buffer[0]); // uppercase

        // printing the total price
        if (buffer[0] == 'N' && buffer[1] == '\0') {
            done++;
        }

    }
    
    // total
    float total = 0;
    for (int i = 0; i < counter; i++) {
        total += cartList[i].total_product_price;
    }

    printf("\nThe total price: RM %.2f\n", total);

    return 0;
}

void print_receipt() {
    continue;
}