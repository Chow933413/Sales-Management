#include <stdio.h>
#include "product.h"
#include "cashier.h"
#include "staff.h"

void print_staff_list(const char *label, const struct Staff list[], int count) {
    printf("\n--- %s (Loaded: %d) ---\n", label, count);
    if (count < 0) {
        printf("Failed to open file.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("[%d] ID: %-6s | Name: %-20s | Pass: %-12s | Counter: %d\n",
               i + 1, list[i].id, list[i].name, list[i].password, list[i].counter);
    }
}

int main() {
    
    struct Staff list[MAX_STAFF];

    // Load data files
    int m_count = load_staff(MANAGER_DATA_FILE, list, MAX_STAFF);
    print_staff_list("manager.dat", list, m_count);

    int a_count = load_staff(ASSISTANT_DATA_FILE, list, MAX_STAFF);
    print_staff_list("assistant.dat", list, a_count);

    int c_count = load_staff(CASHIER_DATA_FILE, list, MAX_STAFF);
    print_staff_list("cashier.dat", list, c_count);

    char *dirty_path = "data/test_dirty.dat";
    FILE *fp = fopen(dirty_path, "wb");
    if (fp != NULL) {
        fprintf(fp, "\n");                                                                 // Blank line -> skip
        fprintf(fp, "C001|Alice|pass123|1\n");                                             // Valid LF -> keep
        fprintf(fp, "C002|MissingCounter|pass123\n");                                      // Missing field -> skip
        fprintf(fp, "C003|BadCounter|pass123|abc\n");                                      // Non-numeric counter -> skip
        fprintf(fp, "C004|NameWayTooLongExceedingFiftyCharactersLimitForArray|pass|2\n");    // Too long -> skip
        fprintf(fp, "C005|Bob CRLF|secret99|3\r\n");                                       // Valid CRLF -> keep
        fclose(fp);
    }

    int test_count = load_staff(dirty_path, list, MAX_STAFF);
    print_staff_list("test_dirty.dat (Expected: 2 valid records: C001 and C005)", list, test_count);

    // test for next id
    printf("\nNext ID number: %d (Expected: 6)\n", get_next_id_num(list, test_count));
    printf("Next Counter  : %d (Expected: 4)\n", get_next_counter(list, test_count));

    const struct Staff *found = find_staff_by_id(list, test_count, "C005");
    printf("Find C005     : %s\n", found ? found->name : "Not found");

    int saved = save_staff("data/test_saved.dat", list, test_count);
    printf("save_staff    : %s\n", saved ? "Success" : "Failed");

    return 0;

    // === Cashier ===
    // struct Product productList[MAX_SIZE];
    // int num_products = load_product(productList, MAX_SIZE);

    // if (num_products < 0) {
    //     printf("Error: Failed to load products.\n");
    //     return 1;
    // }

    // int status = run_checkout(productList, num_products);
    // switch (status) {
    //     case 0:
    //         // Checkout completed normally (or cart was empty)
    //         return 0;

    //     case 1:
    //         printf("\nInput closed. Exiting...\n");
    //         return 0;

    //     case 2:
    //         printf("\nCheckout error: Receipt could not be saved to disk. Exiting...\n");
    //         return 1;

    //     default:
    //         printf("\nUnexpected checkout error (code %d). Exiting...\n", status);
    //         return 1;
    // }


    return 0;
}

