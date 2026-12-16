#ifndef CASHIER_H
#define CASHIER_H

#define MAX_NUM 50

struct CartItem {
    char text[256];
    char code[5];
    char name[20];
    float unit_price;
    float total_product_price;
    float total_price;
    int quantity;
};

#endif