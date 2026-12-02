#include <stdio.h>

enum { BUFFER_SIZE = 512 };

int main(void) {
    char *input_file_path = "./input.txt";
    char input_buf[BUFFER_SIZE];
    FILE *input_file = fopen(input_file_path, "rb");
    if (input_file == NULL) {
        perror("failed to open input file");
        return 1;
    }

    int robot_ptr = 0;
    int steps_count[6] = {0};

    unsigned int to_read = 0;

    /* So basically we count occurences of each color in the robot's program.
    steps_count[0] counts "r"s, steps_count[1] counts "v"s, and so on.. */

    while ((to_read = fread(input_buf, sizeof input_buf[0], BUFFER_SIZE, input_file)) > 0) {
        for (unsigned int i = 0; i < to_read; ++i) {
            switch(input_buf[i]) {
                case 'r': steps_count[0] += 1; break;
                case 'v': steps_count[1] += 1; break;
                case 'b': steps_count[2] += 1; break;
                case 'g': steps_count[3] += 1; break;
                case 'y': steps_count[4] += 1; break;
                case 'o': steps_count[5] += 1; break;
                default: break;
            }
        }
    }

    /* because we start at "r" the furthest step that could be done is to another "r" (distance 6).
    after we run out of "r"s the most optimal color we could step to would be "v", because it's
    5 'units' away from any "r". so we need to subtract 1 in the next step. but if there are no "v"s
    to step to, go to the next furthest available color from "v" -> "b". the steps we need to
    subtract will cumulate, and will be reset when we step to that color in the while loop.
    the "steps_count" array is already arranged in a way that ensures optimal way to step through
    colors, and a simple for loop suffice */

    int off = 0;
    for (int i = 0; i < 6; ++i) {
        while (steps_count[i] > 0) {
            robot_ptr += 6 - off;
            off = 0;
            steps_count[i] -= 1;
        }
        off += 1;
    }

    if (ferror(input_file)) {
        puts("an error occured during reading file");
        fclose(input_file);
        return 1;
    }

    printf("%d\n", robot_ptr);

    fclose(input_file);
    return 0;
}
