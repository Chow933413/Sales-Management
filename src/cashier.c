#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "product.h"
#include "cashier.h"
#include "utils.h"

int append_daily_log(struct CartItem cartList[],int line_count, int receipt_num, int counter_num, char *date_str, char *time_str) {
    char log_filename[100];
    
    // Building the filename for the YYMMDD.txt
    snprintf(log_filename, sizeof(log_filename), "sales_log/%s.txt", date_str);

    // open the log file
    FILE *log_file = fopen(log_filename, "a");
    
    // check if the log file exist
    if (log_file == NULL) {
        printf("\n[WARNING] Receipt saved, but failed to update daily sales log '%s'.\n", log_filename);
        printf("Please check that the 'sales_log/' folder exists.\n");
        return 0;
    }

    for (int i = 0; i < line_count; i++) {
        float line_total = cartList[i].quantity * cartList[i].unit_price;

         // Format: receipt_no|date|time|counter|code|name|qty|unit_price|line_total
        fprintf(log_file, "%05d|%s|%s|%d|%-6s|%-18s|%3d|%7.2f|%8.2f\n",
            receipt_num,
            date_str,
            time_str,
            counter_num,
            cartList[i].code,
            cartList[i].name,
            cartList[i].quantity,
            cartList[i].unit_price,
            line_total
        );
    }

    fclose(log_file);
    return 1;
}

int get_last_receipt_num(void) {
    FILE *file = fopen(RECEIPT_STATE_FILE, "r");
    
    // check if the file exists
    if (file == NULL) { return 0; }
    
    // fallback if file is empty
    int last_num = 0;
    if (fscanf(file, "%d", &last_num) != 1 || last_num < 0) { last_num = 0; }

    fclose(file);
    return last_num;
}

int save_last_receipt_num(int receipt_num) {
    FILE *file = fopen(RECEIPT_STATE_FILE, "w");

    if (file == NULL) {
        printf("[Warning] Could not update %s\n", RECEIPT_STATE_FILE);
        return 0;
    }

    // save the receipt number into the file
    fprintf(file, "%d\n", receipt_num);
    fclose(file);
    return 1;
}

int save_receipt_file(struct CartItem cartList[], int line_count, int receipt_num, int counter_num, char *date_time, char *file_timestamp) {
    char filename[120];
    
    // Building the filename: receipts/ YYYYMMDD_HHMMSS_counter_receiptnumber.txt
    snprintf(filename, sizeof(filename), "receipts/%s_%d_%05d.txt", file_timestamp, counter_num, receipt_num);

    // opening the receipt file
    FILE *receipt_file = fopen(filename, "w");
    if (receipt_file == NULL) {
        printf("\n[Error] Could not save receipt to '%s'.\n", filename);
        printf("Sale was NOT recorded! Please check that the 'receipts/' folder exists.\n");
        return 0;
    }

    // printing the receipt into the file
    print_receipt(receipt_file, cartList, line_count, receipt_num, counter_num, date_time);
    fclose(receipt_file);

    printf("\nReceipt saved to %s\n", filename);
    return 1;
}

void print_receipt(FILE *file, struct CartItem cartList[], int line_count, int receipt_num, int count_num, char *date_time) {
    float grand_total = 0.00;
    // printing the receipt format

    fprintf(file, "=================================================\n");
    fprintf(file, "               FRESH MART GROCERY                \n");
    fprintf(file, "           Sepang, Selangor, Malaysia            \n");
    fprintf(file, "=================================================\n");
    fprintf(file, "Receipt No: %05d                    Counter: %05d\n", receipt_num, count_num);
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

int run_checkout(struct Product productList[], int num_products) {
    int receipt_num = get_last_receipt_num() + 1; // read at start then add 1 

    struct CartItem cartList[MAX_NUM];
    int line_count = 0;

    while (1) {
        if (line_count >= MAX_NUM) {
            printf("\nCart is full (Max %d items reached).\n", MAX_NUM);
            break;
        }

        // finding the products
        char input[50]; 
        if (! get_input("\nEnter Product Code (or 'DONE' to finish): ", input, sizeof(input))) { return 1; }
        
        // change the input to uppercase
        for (int i = 0; input[i] != '\0'; i++) { input[i] = toupper((unsigned char)input[i]);}

        // if "DONE" we break the loop
        if (strcmp(input, "DONE") == 0) { break; }
        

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
            if (sscanf(qtyBuffer, "%d %c", &quantity, &extra) == 1 && quantity >= 1 && quantity <= 100) { break; } 
            
            // Invalid input
            printf("Invalid quantity! Enter a quantity number (1-100) or press Enter to cancel.\n");
            
        }

        if (cancelled) { continue; }


        // Copy code
        strncpy(cartList[line_count].code, item->code, sizeof(cartList[line_count].code) - 1);
        cartList[line_count].code[sizeof(cartList[line_count].code) - 1] = '\0';

        // Copy name
        strncpy(cartList[line_count].name, item->name, sizeof(cartList[line_count].name)  - 1);
        cartList[line_count].name[sizeof(cartList[line_count].name) - 1] = '\0';

        // Copy the unit price
        cartList[line_count].unit_price = item->price;

        // Copy the quantity
        cartList[line_count].quantity = quantity;

        line_count++;
        printf("Added %d x %s to cart.\n", quantity, item->name);
        
    }
    
    // skip empty carts for avoiding the receipt being wasted
    if (line_count <= 0) {
        printf("\nCart is empty. No receipt generated.\n");
        return 0;
    }

    // capturing the timestamp as saving the receipt
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    char date_time[32];   // YYYY-MM-DD HH:MM:SS (for receipt printout)
    char date_str[16];       // YYYYMMDD (for log filename & log date field)
    char time_str[16];       // HHMMSS (for log time field)
    char file_timestamp[32]; // YYYYMMDD_HHMMSS (for receipt filename)

    strftime(date_time, sizeof(date_time), "%Y-%m-%d %H:%M:%S", t);
    strftime(date_str, sizeof(date_str), "%Y%m%d", t);
    strftime(time_str, sizeof(time_str), "%H%M%S", t);
    strftime(file_timestamp, sizeof(file_timestamp), "%Y%m%d_%H%M%S", t);


    // print to the terminal
    print_receipt(stdout, cartList, line_count, receipt_num, DEFAULT_COUNTER, date_time);

    // save the file and returns 2 if fail
    if (!save_receipt_file(cartList, line_count, receipt_num, DEFAULT_COUNTER, date_time, file_timestamp)) { return 2; }

    // increase receipt number after file is saved
    save_last_receipt_num(receipt_num);

    // append to daily sales log 
    append_daily_log(cartList, line_count, receipt_num, DEFAULT_COUNTER, date_str, time_str);

    return 0;
}

