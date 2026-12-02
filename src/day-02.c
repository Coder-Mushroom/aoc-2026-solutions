#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

typedef enum waypoint {
    RED = 0,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    VIOLET,
} Waypoint;

typedef struct max_jump {
    int jump;
    size_t waypoint;
} MaxJump;

Waypoint char_to_waypoint(char input) {
    Waypoint cast = RED;

    switch (input) {
        case 'r':
            cast = RED;
            break;
        case 'o':
            cast = ORANGE;
            break;
        case 'y':
            cast = YELLOW;
            break;
        case 'g':
            cast = GREEN;
            break;
        case 'b':
            cast = BLUE;
            break;
        case 'v':
            cast = VIOLET;
            break;
    }

    return cast;
}

int calc_jump(Waypoint curr, Waypoint next) {
    int jump = (int)(next - curr);

    if (jump <= 0) {
        jump += 6;
    }

    return jump;
}

MaxJump get_max_jump(size_t *counters, int *jumps) {
    MaxJump max = { .jump = 0, .waypoint = 0 };

    for (size_t i = 0; i <= VIOLET; i++) {
        if (jumps[i] > max.jump) {
            max.jump = jumps[i];
            max.waypoint = i;
        }
    }

    counters[max.waypoint]--;
    return max;
}

int main(int argc, char **argv) {
    FILE *input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error reading input file\n");
        exit(1);
    }

    size_t distance = 0;
    size_t max_distance = 0;
    size_t counters[VIOLET + 1] = { 0 };

    Waypoint current_waypoint = RED;
    Waypoint next_waypoint = RED;
    char next_char = '\0';
    while (fscanf(input_file, "%c", &next_char) == 1) {
        if (next_char == '\n') continue;
        next_waypoint = char_to_waypoint(next_char);
        counters[next_waypoint]++;

        distance += calc_jump(current_waypoint, next_waypoint);
        current_waypoint = next_waypoint;
    }

    size_t waypoint_count = 0;
    for (size_t i = 0; i <= VIOLET; i++) {
        waypoint_count += counters[i];
    }

    current_waypoint = RED;
    MaxJump current_jump = { .jump = 0, .waypoint = 0 };
    int jumps[VIOLET + 1] = { 0 };
    for (size_t i = 0; i < waypoint_count; i++) {
        for (size_t j = 0; j <= VIOLET; j++) {
            jumps[j] = 0;
            if (counters[j] > 0) {
                jumps[j] = calc_jump(current_waypoint, j);
            }
        }

        current_jump = get_max_jump(&counters[0], &jumps[0]);
        max_distance += current_jump.jump;
        current_waypoint = current_jump.waypoint;
    }

    printf("DISTANCE: %zu\n", distance);
    printf("MAX DISTANCE: %zu\n", max_distance);

    fclose(input_file);

    return 0;
}
