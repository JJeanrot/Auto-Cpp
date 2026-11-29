#include "generateFile.h"

void generateCppFile(char *headerBuffer, char *sourcePath, char *headerFileName) {
    FILE *file = fopen(sourcePath, "w+");
    char *headerName = headerFileName;
    int headerNameLength = getCharptrLength(headerFileName);

    if (file == NULL) {
        perror("file");
    }

    addHeaderInclude(file, headerName, headerNameLength);

    exploreHeaderBuffer(file, headerBuffer);

    fclose(file);
}

void addHeaderInclude(FILE *file, char *headerName, int headerNameLength) {
    fwrite("#include \"", 1, 10, file);
    fwrite(headerName, 1, 3, file);
    fwrite("\"\n", 1, headerNameLength, file);
}

char *exploreHeaderBuffer(FILE *file, char *headerBuffer) {
    int line = 1;
    int i = 0;
    char currentChar = headerBuffer[i];
    //isCurrentLineFunctionDeclaration(headerBuffer + i);

    while (headerBuffer[i] != '\0') {
        char *curSignature = NULL;
        if (currentChar == '\n') {
            line++;
            if (isCurrentLineFunctionDeclaration(headerBuffer + i + 1, &curSignature)) {
                addFunctionDefinition(file, curSignature);
            }
        }

        i++;
        currentChar = headerBuffer[i];
    }

}

int isCurrentLineFunctionDeclaration(char *line, char **signature) {
    int totalLineOffset = 0;

    // Get the return type
    int returnTypeSize;
    char *returnType = getReturnType(line, &returnTypeSize);
    totalLineOffset += returnTypeSize;
    if (returnType == NULL) {
        return 0;
    }
    //printf("return type : %s ", returnType);
    //printf("size : %d \n", returnTypeSize);


    // Check for the space between the return type and the function name
    if (line[totalLineOffset] != ' ') {
        return 0;
    }
    totalLineOffset++;

    // Get the function name
    int functionNameSize;
    char *functionName = getFunctionName(line + 5, &functionNameSize);
    totalLineOffset += functionNameSize;
    if (functionName == NULL) {
        return 0;
    }
    //printf("function name : %s ", functionName);
    //printf("size : %d ", functionNameSize);

    // Check the final thing is valid
    if (line[totalLineOffset+0] != '(' ||
        line[totalLineOffset+1] != ')' ||
        line[totalLineOffset+2] != ';') {
        return 0;
    }   

    (*signature) = buildSignature(returnType, functionName, returnTypeSize, totalLineOffset);

    free(functionName);

    return 1;
}

char *buildSignature(char *type, char *fName, int typeLen, int lineOffset) {
    char *signature = malloc(lineOffset + 1);
    copyFromBuffer(type, signature, 0);
    signature[typeLen] = ' ';
    copyFromBuffer(fName, signature, typeLen + 1);
    signature[lineOffset] = '(';
    signature[lineOffset + 1] = ')';
    signature[lineOffset + 2] = '\0';
    return signature;
}

void addFunctionDefinition(FILE *file, char *functionSignature) {
    int signatureLength = getCharptrLength(functionSignature);
    fwrite(functionSignature, 1, signatureLength, file);
    fwrite("\n{\n\t\n}\n\n", 1, 8, file);
}


