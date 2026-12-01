#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

#include "lib/comparators.h"

typedef struct container_id {
    int key;
    size_t count;
} ContainerID;

ContainerID get_max_with_ceil(int *arr, size_t n, ContainerID prev, int extra_key) {
    ContainerID max = { .key = -1, .count = 0 };

    int curr = arr[0];
    size_t curr_count = 0;
    for (size_t i = 0; i <= n; i++) {
        if (arr[i % n] == curr) {
            curr_count++;
            continue;
        }

        if (curr_count > max.count && curr_count <= prev.count && curr != prev.key && curr != extra_key) {
            max.key = curr;
            max.count = curr_count;
        }

        curr = arr[i % n];
        curr_count = 1;
    }

    return max;
}

ContainerID get_min_with_floor(int *arr, size_t n, ContainerID prev, int extra_key) {
    ContainerID min = { .key = -1, .count = SIZE_MAX };

    int curr = arr[0];
    size_t curr_count = 0;
    for (size_t i = 0; i <= n; i++) {
        if (arr[i % n] == curr) {
            curr_count++;
            continue;
        }

        if (curr_count < min.count && curr_count >= prev.count && curr != prev.key && curr != extra_key) {
            min.key = curr;
            min.count = curr_count;
        }

        curr = arr[i % n];
        curr_count = 1;
    }

    return min;
}

int main(int argc, char **argv) {
    FILE *input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error reading input file\n");
        exit(1);
    }

    int id = 0;
    size_t lines = 0;
    while (fscanf(input_file, "%d", &id) == 1) {
        lines++;
    }

    fseek(input_file, 0, SEEK_SET);

    int ids[lines];
    for (size_t i = 0; i < lines; i++) {
        fscanf(input_file, "%d", &ids[i]);
    }

    qsort(ids, lines, sizeof(ids[0]), default_int_compare);

    ContainerID first_max = get_max_with_ceil(&ids[0], lines, (ContainerID) { .key = -1, .count = SIZE_MAX }, -1);
    ContainerID second_max = get_max_with_ceil(&ids[0], lines, first_max, -1);
    ContainerID third_max = get_max_with_ceil(&ids[0], lines, second_max, first_max.key);

    ContainerID first_min = get_min_with_floor(&ids[0], lines, (ContainerID) { .key = -1, .count = 0 }, -1);
    ContainerID second_min = get_min_with_floor(&ids[0], lines, first_min, -1);
    ContainerID third_min = get_min_with_floor(&ids[0], lines, second_min, first_min.key);

    printf("Max 3 IDs: %d\n", first_max.key * second_max.key * third_max.key);
    printf("Min 3 IDs: %d\n", first_min.key * second_min.key * third_min.key);

    fclose(input_file);

    return 0;
}
