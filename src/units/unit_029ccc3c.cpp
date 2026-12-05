#include "botw/teardown.h"

extern "C" bool fn_029cc84c(void* p) { return false; }

extern "C" bool fn_029cc854(void* p) { return false; }

extern "C" bool fn_029cc860(void* p) { return true; }

extern "C" void fn_029cc964(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029cc978(void* p) { return true; }

extern "C" void fn_029cca00(void*) {}
