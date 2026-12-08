#include "avlset.h"
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();

    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }
    char cmd[32];

    int status = EXIT_SUCCESS;
    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "INSERT") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            avlset_insert(set, x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            avlset_delete(set, x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            if (avlset_exists(set, x)) {
                printf("true\n");
            } else {
                printf("false\n");
            }
        } else if (strcmp(cmd, "NEXT") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            int32_t res;
            if (avlset_next(set, x, &res)) {
                printf("%" PRId32 "\n", res);
            } else {
                printf("none\n");
            }
        } else if (strcmp(cmd, "PREV") == 0) {
            int32_t x;
            if (scanf("%" SCNd32, &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            int32_t res;
            if (avlset_prev(set, x, &res)) {
                printf("%" PRId32 "\n", res);
            } else {
                printf("none\n");
            }
        }
    }
    avlset_destroy(set);
    return status;
}
