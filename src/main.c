#include <stdio.h>
#include "product.h"

int main() {
    
    struct Product productList[MAX_SIZE];

    load_product(productList, MAX_SIZE);

    return 0;
}