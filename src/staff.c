#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "staff.h"

int split_staff_line(char *line, struct Staff *staff) {
    char *fields[STAFF_FIELD];  
    char *start = line;

    // splitting the '|' for the first 3 fields
    for (int i = 0; i < STAFF_FIELD - 1; i++) {
        fields[i] = start;
        
        // searching for the '|'
        char *pipe = strchr(start, '|');
        if (pipe == NULL) { return 0; }
        
        // change it to '\0'
        *pipe = '\0';
        start = pipe + 1;
    }

    fields[STAFF_FIELD - 1] = start;

    // checking is there any '|' left and also is there 4 of the fields
    if (strchr(fields[STAFF_FIELD - 1], '|') != NULL) { return 0; }

    // assign the lengths to each variable
    size_t id_len = strlen(fields[0]);
    size_t name_len = strlen(fields[1]);
    size_t pwd_len = strlen(fields[2]);

    // checking if the lengths are valid
    if (id_len == 0 || id_len >= MAX_STAFF_ID ||
        name_len == 0 || name_len >= MAX_STAFF_NAME ||
        pwd_len == 0 || pwd_len >= MAX_STAFF_PASSWORD ||
        fields[3][0] == '\0') { return 0; }

    // copying the id, name, pwd, counter number into the corresponding staff struct
    strcpy(staff->id, fields[0]);
    strcpy(staff->name, fields[1]);
    strcpy(staff->password, fields[2]);
   
    // turning the counter from text into int if using (int)fields[3] would turn the address of it into integer
    int counter = 0;
    char extra;
    if (sscanf(fields[3], "%d %c", &counter, &extra) != 1 || counter < 0) { return 0; }
    staff->counter = counter;
    
    return 1;    
}

int load_staff(char *filepath, struct Staff staffList[], int max_size) {
    
    // Opening the corresponding file ( manager.dat, cashier.dat, assistant.dat )
    FILE *file = fopen(filepath, "r");
    if (file == NULL) {
        return -1;
    }

    char line[512];
    int count = 0;
    
    while (count < max_size && fgets(line, sizeof(line), file) != NULL) {
        // strip \r and \n for (\r for Escape and \n for Enter)
        line[strcspn(line, "\r\n")] = '\0';

        // skip blank lines
        if (line[0] == '\0') { continue; }

        // loading the staff into the staff list using a temporary storage
        struct Staff temp;
        if (split_staff_line(line, &temp)) { staffList[count++] = temp; }
    }

    fclose(file);
    return count;
    
}

// returns the specific staff structure
struct Staff *find_staff_by_id(struct Staff staffList[], int count, char *id) {
    
    // looping with comparing the staffid
    for (int i = 0; i < count; i++) {
        // returns the specific struct
        if (strcmp(staffList[i].id, id) == 0) { return &staffList[i]; }
    }

    return NULL;
}

int save_staff(char *filepath, struct Staff staffList[], int count) {
    
    // printing the temporary file into the staff file
    char temp_path[128];
    snprintf(temp_path, sizeof(temp_path), "%s.tmp", filepath);

    // opening the temp file
    FILE *file = fopen(temp_path, "w");
    if (file == NULL) { return 0; }

    // removing the temp file and assign the values into the staffList
    for (int i = 0; i < count; i++) {
        if (fprintf(file, "%s|%s|%s|%d\n",
            staffList[i].id,
            staffList[i].name,
            staffList[i].password,
            staffList[i].counter) < 0) {
            fclose(file);
            remove(temp_path);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        remove(temp_path);
        return 0;
    }
    
    // Remove old file
    remove(filepath);

    if (rename(temp_path, filepath) != 0) {
        printf("Error: Could not rename '%s' to '%s'. Data preserved in '%s'.\n", temp_path, filepath, temp_path);
        return 0;
    }

    return 1;
}

int get_next_id_num(struct Staff staffList[], int count) {
    int highest = 0;
    
    for (int i = 0; i < count; i++) {

        // checking the ID jas at least 2 characters
        if (strlen(staffList[i].id) > 1) {

            // converts the remaining numeric string into integer "A001"
            int num = atoi(&staffList[i].id[1]);
            if (num > highest) { highest = num; }
        }
    }

    return highest + 1;
}

int get_next_counter(struct Staff staffList[], int count) {
    int highest = 0;

    for (int i = 0; i < count; i++) {
        if (staffList[i].counter > highest) { highest = staffList[i].counter; }
    }

    return highest + 1;
}
