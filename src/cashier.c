#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "product.h"
#include "cashier.h"
#include "utils.h"


int run_checkout(struct Product productList[], int num_products) {
     
    int done = 0;
    struct CartItem cartList[MAX_NUM];
    int line_count = 0;

    while (done == 0) {
        if (line_count >= MAX_NUM) {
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
        strncpy(cartList[line_count].code, item->code, sizeof(cartList[line_count].code) - 1);
        cartList[line_count].code[sizeof(cartList[line_count].code) - 1] = '\0';

        // Copy name
        strncpy(cartList[line_count].name, item->name, sizeof(cartList[line_count].name)  - 1);
        cartList[line_count].name[sizeof(cartList[line_count].name) - 1] = '\0';

        // Copy the unit price
        cartList[line_count].unit_price = item->price;

        // Copy the total price
        cartList[line_count].total_product_price = total_product_price;

        // Copy the quantity
        cartList[line_count].quantity = quantity;

        line_count++;
        
        // asking again
        char buffer[50];
        if (!get_input("\nDone! Enter a new product? (y / n): ", buffer, sizeof(buffer))) { return 1; }
        buffer[0] = toupper((unsigned char)buffer[0]); // uppercase

        // printing the total price
        if (buffer[0] == 'N' && buffer[1] == '\0') {
            done++;
        }

    }
    
    print_receipt(stdout, cartList, line_count , 1, 1, "2026-12-17 13:15");

    return 0;
}

void print_receipt(FILE *file, struct CartItem cartList[], int line_count, int receipt_num, int count_num,   char *date_time) {
    float grand_total = 0.00;
    // printing the receipt format

    fprintf(file, "=================================================\n");
    fprintf(file, "               FRESH MART GROCERY                \n");
    fprintf(file, "           Sepang, Selangor, Malaysia            \n");
    fprintf(file, "=================================================\n");
    fprintf(file, "Receipt No: %-05d Counter: %05d\n", receipt_num, count_num);
    fprintf(file, "Date: %s\n", date_time);
    fprintf(file, "-------------------------------------------------\n");
    
    // printing the item list
    fprintf(file, "%-6s %-19s %3s %8s %9s\n", "Code", "Item", "Qty", "Unit", "Total");
    fprintf(file, "-------------------------------------------------\n");

    if (line_count <= 0) { fprintf(file, "Cart is empty\n"); }
    else {
        for (int i = 0; i < line_count; i++) {
            // calculating the grand total
            float line_total = cartList[i].quantity * cartList[i].unit_price;
            grand_total += line_total;

            // printing each product for each line
            fprintf(file, "%-6s %-19s %3d %8.2f %9.2f\n", 
                cartList[i].code,
                cartList[i].name,
                cartList[i].quantity,
                cartList[i].unit_price,
                line_total
            );
        }

        //printing the grand total price
        fprintf(file, "-------------------------------------------------\n");
        fprintf(file, "%-39s %9.2f\n", "TOTAL (RM):", grand_total);
        fprintf(file, "=================================================\n");
        fprintf(file, "          Thank you for shopping with us!        \n");
        fprintf(file, "=================================================\n");
    }
}