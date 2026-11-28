#ifndef EXPLORE_FILE_H
#define EXPLORE_FILE_H

#include "stdlib.h"
#include "stdio.h"

/** Checks if the given line begins with "void".
 *  If it is "void", that means we can check for a function declaration.
 *  @param line line to check, goes to the end of the file
 *  @return 1 if the line starts with "void", 0 otherwise
 */
int isVoid(char *line);

/** Checks if the given line begins with "int".
 *  If it is "int", that means we can check for a function declaration.
 *  @param line line to check, goes to the end of the file
 *  @return 1 if the line starts with "int", 0 otherwise
 */
int isInt(char *line);

/** Checks if the given line begins with "double".
 *  If it is "double", that means we can check for a function declaration.
 *  @param line line to check, goes to the end of the file
 *  @return 1 if the line starts with "double", 0 otherwise
 */
int isDouble(char *line);

/** Checks if the given line begins with "bool".
 *  If it is "bool", that means we can check for a function declaration.
 *  @param line line to check, goes to the end of the file
 *  @return 1 if the line starts with "bool", 0 otherwise
 */
int isBool(char *line);

/** Checks if the given line begins with "float".
 *  If it is "float", that means we can check for a function declaration.
 *  @param line line to check, goes to the end of the file
 *  @return 1 if the line starts with "float", 0 otherwise
 */
int isFloat(char *line);

/** Checks if the given line begins with "char".
 *  If it is "char", that means we can check for a function declaration.
 *  @param line line to check, goes to the end of the file
 *  @return 1 if the line starts with "char", 0 otherwise
 */
int isChar(char *line);

char *getFunctionName(char *linePiece, int *nameSize);

#endif
