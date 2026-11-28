#include "generateFile.h"

void generateCppFile(char *headerBuffer, char *sourcePath, char *headerFileName) {
    FILE *file = fopen(sourcePath, "w+");
    char *headerName = headerFileName;
    int headerNameLength = getCharptrLength(headerFileName);

    if (file == NULL) {
        perror("file");
    }

    addHeaderInclude(file, headerName, headerNameLength);

    exploreHeaderBuffer(headerBuffer);

    fclose(file);
}

void addHeaderInclude(FILE *file, char *headerName, int headerNameLength) {
    fwrite("#include \"", 1, 10, file);
    fwrite(headerName, 1, 3, file);
    fwrite("\"\n", 1, headerNameLength, file);
}

char *exploreHeaderBuffer(char *headerBuffer) {
    int line = 1;
    int i = 0;
    char currentChar = headerBuffer[i];
    isCurrentLineFunctionDeclaration(headerBuffer + i);

    while (headerBuffer[i] != '\0') {
        if (currentChar == '\n') {
            line++;
            if (isCurrentLineFunctionDeclaration(headerBuffer + i + 1)) {
                printf("line : %d, void function\n", line);
            }
        }

        i++;
        currentChar = headerBuffer[i];
    }

}

int isCurrentLineFunctionDeclaration(char *line) {
    // Tries to read a void
    
    if (line[0] != '\0' && line[0] == 'v' &&
        line[1] != '\0' && line[1] == 'o' &&
        line[2] != '\0' && line[2] == 'i' &&
        line[3] != '\0' && line[3] == 'd') {
        return 1;
    }

    return 0;
}

