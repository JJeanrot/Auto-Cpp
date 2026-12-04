#include "exploreFile.h"

char *getReturnType(char *line, int *typeSize) {
    if (isSpecifiedType(line, "void", 4, typeSize)) {
        return "void";
    }
    if (isSpecifiedType(line, "bool", 4, typeSize)) {
        return "bool";
    }
    if (isSpecifiedType(line, "int", 3, typeSize)) {
        return "int";
    }
    if (isSpecifiedType(line, "long", 4, typeSize)) {
        return "long";
    }
    if (isSpecifiedType(line, "char", 4, typeSize)) {
        return "char";
    }
    if (isSpecifiedType(line, "double", 6, typeSize)) {
        return "double";
    }

    return NULL;
}

int isSpecifiedType(char *line, char *type, int primTypeSize, int *typeSize) {
    int c = 1;
    int i = 0;

    while (primTypeSize > i && c == 1) {
        c = c && line[i] != '\0' && line[i] == type[i];
        i++;
    }

    while (line[i] == '*') {
        i++;
    }

    if (c != 0) {
        *typeSize = i; 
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

int areArgsValid(char *linePiece) {
    int addOffset = 0;
    char curChar = linePiece[addOffset];

    while (curChar != '\0' && curChar != ')') {
        // 1 Get the arg type
        int argTypeSize;
        char *argType = getReturnType(linePiece+addOffset, &argTypeSize);
        addOffset += argTypeSize;
        if (argType == NULL) {
            return -1;
        }
        
        // 2 Get the space
        if (linePiece[addOffset] != ' ') {
            return -1;
        }
        addOffset++;

        // 3 Get the name
        curChar = linePiece[addOffset];
        while (curChar != '\0' && curChar != ')' && curChar != ',') {
            addOffset++;
            curChar = linePiece[addOffset];
        }
        if (curChar == ',') {
            addOffset++;
            if (linePiece[addOffset] == ' ') {
                addOffset++;
            }
        }
    }

    if (curChar == '\0') {
        return -1;
    }
    if (linePiece[addOffset + 1] != ';') {
        return -1;
    }

    return addOffset;
}
