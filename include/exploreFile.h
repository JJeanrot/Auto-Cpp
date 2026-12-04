#ifndef EXPLORE_FILE_H
#define EXPLORE_FILE_H

#include "returnType.h"

#include "stdlib.h"
#include "stdio.h"

extern int nValidTypes;
extern struct returnType *validTypes;

void initValidTypes();

char *getReturnType(char *line, int *typeSize);

/** Checks if the given line begins with the specified type.
 *  If it is that type, in a pool specified in getReturnType, that means we can check for a function declaration.
 *  @param line line to check, goes to the end of the file
 *  @param type type to check
 *  @return 1 if the line starts with "void", 0 otherwise
 *  @see getReturnType
 */
int isSpecifiedType(char *line, char *type, int primTypeSize, int *typeSize);

char *getFunctionName(char *linePiece, int *nameSize);

int areArgsValid(char *linePiece);

char *getReturn(char *type);

#endif
