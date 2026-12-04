#include "generateFile.h"

void generateCppFile(char *headerBuffer, char *sourcePath, char *headerFileName) {
    FILE *file = fopen(sourcePath, "w+");
    char *headerName = headerFileName;
    int headerNameLength = getCharptrLength(headerFileName);

    if (file == NULL) {
        perror("file");
    }

    initValidTypes();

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

    // 1 Get the return type
    int returnTypeSize;
    char *returnType = getReturnType(line, &returnTypeSize);
    totalLineOffset += returnTypeSize;
    if (returnType == NULL) {
        return 0;
    }

    // 2 Check for the space between the return type and the function name
    if (line[totalLineOffset] != ' ') {
        return 0;
    }
    totalLineOffset++;

    // 3 Get the function name
    int functionNameSize;
    char *functionName = getFunctionName(line + totalLineOffset, &functionNameSize);
    totalLineOffset += functionNameSize;
    if (functionName == NULL) {
        return 0;
    }

    // 4 Check the final thing is valid
    if (line[totalLineOffset] != '(') {
        return 0;
    }
    int argsOffset = areArgsValid(line + totalLineOffset + 1);
    if (argsOffset == -1) {
        return 0;
    }
    totalLineOffset += argsOffset;

    (*signature) = buildSignature(line, totalLineOffset);

    free(functionName);

    return 1;
}

char *buildSignature(char *line, int lineOffset) {
    char *signature = malloc(lineOffset);
    int o = 0;
    while (line[o] != '\0' && line[o] != '\n') {
        char c = line[o];
        signature[o] = c;
        o++;
    }

    signature[lineOffset+2] = '\0';
    return signature;
}

void addFunctionDefinition(FILE *file, char *functionSignature) {
    int signatureLength = getCharptrLength(functionSignature);
    fwrite(functionSignature, 1, signatureLength-1, file);
    fwrite("\n{\n\t", 1, 4, file);
    
    int returnTypeSize;
    char *returnType = getReturnType(functionSignature, &returnTypeSize);
    if (compareBuffers(returnType, "void") == 1) {
        if (returnTypeSize > getCharptrLength(returnType)-1) {
            fwrite("return nullptr;", 1, 15, file);
        }
        else {
            char *returnLine = getReturn(returnType);
            fwrite(returnLine, 1, getCharptrLength(returnLine)-1, file);
            fwrite(";", 1, 1, file);
        }
    }

    fwrite("\n}\n\n", 1, 4, file);
}


