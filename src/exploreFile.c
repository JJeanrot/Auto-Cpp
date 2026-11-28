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

int isInt(char *line) {
    if (line[0] != '\0' && line[0] == 'i' &&
        line[1] != '\0' && line[1] == 'n' &&
        line[2] != '\0' && line[2] == 't') {
        return 1;
    }

    return 0;
}

int isDouble(char *line) {
    if (line[0] != '\0' && line[0] == 'd' &&
        line[1] != '\0' && line[1] == 'o' &&
        line[2] != '\0' && line[2] == 'u' &&
        line[3] != '\0' && line[3] == 'b' &&
        line[4] != '\0' && line[4] == 'l' &&
        line[5] != '\0' && line[5] == 'e') {
        return 1;
    }

    return 0;
}

int isBool(char *line) {
    if (line[0] != '\0' && line[0] == 'b' &&
        line[1] != '\0' && line[1] == 'o' &&
        line[2] != '\0' && line[2] == 'o' &&
        line[3] != '\0' && line[3] == 'l') {
        return 1;
    }

    return 0;
}

int isFloat(char *line) {
    if (line[0] != '\0' && line[0] == 'f' &&
        line[1] != '\0' && line[1] == 'l' &&
        line[2] != '\0' && line[2] == 'o' &&
        line[3] != '\0' && line[3] == 'a' &&
        line[4] != '\0' && line[4] == 'y') {
        return 1;
    }

    return 0;
}

int isChar(char *line) {
    if (line[0] != '\0' && line[0] == 'c' &&
        line[1] != '\0' && line[1] == 'h' &&
        line[2] != '\0' && line[2] == 'a' &&
        line[3] != '\0' && line[3] == 'r') {
        return 1;
    }

    return 0;
}

char *getFunctionName(char *linePiece, int *nameSize) {
    char *name;
    int i = 0;

    while (linePiece[i] != '\0' &&
           linePiece[i] != '\n' &&
           linePiece[i] != '(') {
        i++;
    }

    if (linePiece[i] == '(') {
        name = malloc(i);
        for (int c = 0; c < i; c++) {
            name[c] = linePiece[c];
        }
        name[i] = '\0';
        *nameSize = i;
        return name;
    }

    *nameSize = 0;
    return NULL;
}
