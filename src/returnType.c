#include "returnType.h"

void initReturnType(struct returnType *rt, char *type, char *definition) {
    rt->returnSize = getCharptrLength(type) - 1;
    rt->type = type;
    rt->definition = definition;
}
