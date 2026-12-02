#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "product.h"

int load_product(struct Product productList[], int max) {
    int count = 0;

    // opens file
    FILE *file = fopen("data/products.txt", "r");

    // check the file exists
    if (file != NULL) {
        // Reading the file
        char line[50];

        // reading line by line
        while (count < max && fgets(line, sizeof(line), file) != NULL) {

            // checking is there empty line
            char *piece = strtok(line, "\n");
            if (piece == NULL) {continue;}

            // split the sentence into 3 tokens
            char *token1 = strtok(line, ",");
            // NULL means keep going on the same line
            char *token2 = strtok(NULL, ",");
            char *token3 = strtok(NULL, ",");

            // check if the tokens are empty
            if (token1 == NULL || token2 == NULL || token3 == NULL) {continue;}

            struct Product *p = &productList[count];

            // the first token which is code || sizeof(...) is to get at most size and minus one so it will delete \0
            strncpy(p->code, token1, sizeof(p->code) - 1);
            p->code[sizeof(p->code) - 1] = '\0'; // adding '\0' to the end of the variable

            // 2nd token (name)
            strncpy(p->name, token2, sizeof(p->name));
            p->name[sizeof(p->name) - 1] = '\0';

            // 3rd token (price)
            p->price = atof(token3);       

            count++;
        }
        printf("The product list has been loaded ...\n");
    }
    else {
        printf("!!!Product file doesn't exists!!!\n");
        return -1;
    }
    fclose(file);

    return count;
}

void list_product(struct Product productList[], int num_products) {
    int count1 = 0;
    printf("No.\t| Code | Name\t\t| Price (RM)\n");
    
    while (count1 < num_products) {

        struct Product *p = &productList[count1];

        printf("%d\t| %s | %-12s\t| %.2f\n", count1+1, p->code, p->name, p->price);

        count1++;
    }
}

// *search_product: the address type
struct Product *search_product(struct Product productList[],int num_products, char input[]) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(input, productList[i].code) == 0) {
            return &productList[i]; // return the address of the code's product
        }
    } 
    return NULL;
}