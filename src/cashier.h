#ifndef CASHIER_H
#define CASHIER_H

#include <stdio.h>
#include "product.h"

#define MAX_NUM 50

struct CartItem {
    char code[5];
    char name[20];
    float unit_price;
    float total_product_price;
    int quantity;
};

int run_checkout(struct Product productList[], int num_products);
void print_receipt(FILE *file, struct CartItem cartList[], int line_count,
                   int receipt_num, int count_num, char *date_time);

#endif