#ifndef CASHIER_H
#define CASHIER_H

#include <stdio.h>
#include "product.h"

#define MAX_NUM 50
#define RECEIPT_STATE_FILE "data/last_receipt.txt"
#define DEFAULT_COUNTER 1

struct CartItem {
    char code[5];
    char name[20];
    float unit_price;
    float total_product_price;
    int quantity;
};

int run_checkout(struct Product productList[], int num_products);

void print_receipt(
    FILE *file, 
    struct CartItem cartList[], 
    int line_count,
    int receipt_num, 
    int count_num, 
    char *date_time
);

int get_last_receipt_num(void);

int save_last_receipt_num(int receipt_num);

int save_receipt_file(
    struct CartItem cartList[], 
    int line_count, 
    int receipt_num, 
    int counter_num, 
    char *date_time, 
    char *file_timestamp
);

int append_daily_log(
    struct CartItem carList[],
    int line_count, 
    int receipt_num, 
    int counter_num, 
    char *date_str, 
    char *time_str
);
                
#endif