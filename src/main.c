#include <stdio.h>
#include "product.h"
#include "cashier.h"

int main() {
    
    struct Product productList[MAX_SIZE];
    int num_products = load_product(productList, MAX_SIZE);

    if (num_products < 0) {
        printf("Error: Failed to load products.\n");
        return 1;
    }

    int status = run_checkout(productList, num_products);
    if (status != 0) {
        printf("\nInput closed. Exiting...\n");
        return 1;
    }

    return 0;
}

