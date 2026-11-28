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
    // Get the return type
    int returnTypeSize;
    const char *returnType = getReturnType(line, &returnTypeSize);
    if (returnType == NULL) {
        return 0;
    }
    //printf("return type : %s ", returnType);
    //printf("size : %d \n", returnTypeSize);


    // Check for the space between the return type and the function name
    if (line[4] != ' ') {
        return 0;
    }

    // Get the function name
    int functionNameSize;
    char *functionName = getFunctionName(line + 5, &functionNameSize);
    if (functionName == NULL) {
        return 0;
    }
    //printf("function name : %s ", functionName);
    //printf("size : %d ", functionNameSize);

    // Check the final thing is valid
    if (line[5+functionNameSize+0] != '(' ||
        line[5+functionNameSize+1] != ')' ||
        line[5+functionNameSize+2] != ';') {
        return 0;
    }   
    free(functionName);
    return 1;
}

