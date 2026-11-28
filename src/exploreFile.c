#include "exploreFile.h"

int isVoid(char *line) {
    if (line[0] != '\0' && line[0] == 'v' &&
        line[1] != '\0' && line[1] == 'o' &&
        line[2] != '\0' && line[2] == 'i' &&
        line[3] != '\0' && line[3] == 'd') {
        return 1;
    }

    return 0;
}
