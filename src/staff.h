#ifndef STAFF_H
#define STAFF_H

#include "common.h"
#include <stddef.h> 

int load_staff(char *path, struct Staff staffList[], int max_size);

struct Staff *find_staff_by_id(
    struct Staff staffList[], 
    int count, 
    char *id
);

int save_staff(char *filespath, struct Staff staffList[], int count);

int get_next_id_num(struct Staff staffList[], int count);

int get_next_counter(struct Staff staffList[], int count);

#endif