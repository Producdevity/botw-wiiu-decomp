#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" bool fn_029e4094(void* p) { return false; }

extern "C" bool fn_029e409c(void* p) { return false; }

extern "C" bool fn_029e40a8(void* p) { return true; }

extern "C" bool fn_029e40b4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029cc86c(void*, const void*);

extern "C" unsigned char data_10184388[];

extern "C" void* fn_029e40bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    fn_029cc86c(storage, arg);
    *(const void**)((char*)storage + 16) = data_10184388;
    return storage;
}

extern "C" void fn_029cc964(void* object, unsigned flags);

extern "C" void fn_029e4120(void* object, unsigned flags) {
    teardown::destroy<fn_029cc964, 0, 0>(object, flags);
}

extern "C" void fn_029cc980(void* context);

extern "C" void fn_029e4178(void* context);

extern "C" void fn_029e44ac(void* context) {
    __schedule_barrier();
    fn_029cc980(context);
    fn_029e4178(context);
}

extern "C" void fn_029cca00(void* context);

extern "C" void fn_029e44e0(void* context) {
    __schedule_barrier();
    fn_029cca00(context);
    fn_029e4178(context);
}
