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

    unsigned int to_read = 0;
    while ((to_read = fread(input_buf, sizeof input_buf[0], BUFFER_SIZE, input_file)) > 0) {
        for (unsigned int i = 0; i < to_read; ++i) {
            int step;
            switch(input_buf[i]) {
                case 'r': step = 0; break;
                case 'o': step = 1; break;
                case 'y': step = 2; break;
                case 'g': step = 3; break;
                case 'b': step = 4; break;
                case 'v': step = 5; break;
                default: step = -1; break; //sentinel value for invalid input character
            }
            if (step == -1) continue;

            int curr_color = robot_ptr % 6;

            if (step == curr_color) {
                robot_ptr += 6;
            } else if (step > curr_color) {
                robot_ptr += (step-curr_color);
            } else {
                robot_ptr += step + (6-curr_color);
            }
        }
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
