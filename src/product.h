#ifndef PRODUCT_H
#define PRODUCT_H

#define MAX_SIZE 100

struct Product {
    char code[5];
    char name[20];
    float price;
};

int load_product(struct Product productList[], int max);
void list_product(int count, struct Product productList[]);

#endif