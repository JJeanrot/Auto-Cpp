#include "exploreFile.h"

const char *getReturnType(char *line, int *typeSize) {
    if (isSpecifiedType(line, "void", 4)) {
        *typeSize = 4;
        return "void";
    }

    return NULL;
}

int isSpecifiedType(char *line, char *type, int typeSize) {
    int c = 1;
    int i = 0;

    while (i < typeSize && c == 1) {
        c = c && line[i] != '\0' && line[i] == type[i];
        i++;
    }

    return c;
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
