#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "product.h"

int main() {
    
    struct Product productList[MAX_SIZE];

    int num_products = load_product(productList, MAX_SIZE);

    if (num_products < 0) {
        printf("Error!");
        return -1;

    } else {
        // list_product(counts, productList);

        // finding the products
        char input[50]; 
        printf("\nEnter Product Code: ");
        fgets(input, sizeof(input), stdin); // gets the input
        input[strcspn(input, "\n")] = '\0'; // delete the '\n'
        input[0] = toupper((unsigned char)input[0]); // uppercase
        
        struct Product *item = search_product(productList, num_products, input); // assign item with the address of the product
        
        if (item == NULL) {
            printf("Not found!\n");
        }
        else {
            printf("Name: %s\tPrice: %.2f", item->name, item->price);
        }
        
    }
    return 0;
}