#ifndef PRODUCT_H
#define PRODUCT_H

#define MAX_SIZE 100

struct Product {
    char code[5];
    char name[20];
    float price;
};

int load_product(struct Product productList[], int max);
void list_product(struct Product productList[], int count);
struct Product *search_product(struct Product productList[],int num_products, char input[]);

#endif