#include "botw/zeroed_pair.h"

extern "C" void* fn_031de264(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void* fn_031de2d0(void* storage) { return zeroed_pair::construct(storage); }

extern "C" float fn_031def0c(void* object) {
    return *(float*)(*(char**)(*(char**)((char*)object + 1276) + 28) + 16);
}
