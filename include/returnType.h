#ifndef RETURN_TYPE_H
#define RETURN_TYPE_H

#include "utils.h"

struct returnType {
    int returnSize;
    char *type;
    char *definition;
};

void initReturnType(struct returnType *rt, char *type, char *definition);

#endif
