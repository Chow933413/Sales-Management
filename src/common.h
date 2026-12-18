#ifndef COMMON_H
#define COMMON_H

#define MAX_STAFF 50
#define MAX_MANAGER 1
#define STAFF_FIELD 4

#define MAX_STAFF_ID 8
#define MAX_STAFF_NAME 50
#define MAX_STAFF_PASSWORD 32


#define PRODUCT_DATA_FILE "data/products.txt"
#define MANAGER_DATA_FILE   "data/manager.dat"
#define ASSISTANT_DATA_FILE "data/assistant.dat"
#define CASHIER_DATA_FILE   "data/cashier.dat"
#define RECEIPT_STATE_FILE  "data/last_receipt.txt"

struct Staff {
    char id[MAX_STAFF_ID];
    char name[MAX_STAFF_NAME];
    char password[MAX_STAFF_PASSWORD];
    int counter;
};

#endif