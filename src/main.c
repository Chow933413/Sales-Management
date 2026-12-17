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
    switch (status) {
        case 0:
            // Checkout completed normally (or cart was empty)
            return 0;

        case 1:
            printf("\nInput closed. Exiting...\n");
            return 0;

        case 2:
            printf("\nCheckout error: Receipt could not be saved to disk. Exiting...\n");
            return 1;

        default:
            printf("\nUnexpected checkout error (code %d). Exiting...\n", status);
            return 1;
    }


    return 0;
}

