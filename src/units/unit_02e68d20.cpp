#include "botw/ghs_intrinsics.h"

extern "C" bool fn_02e67764(void* p) { return false; }

extern "C" bool fn_02e677a4(void* p) { return false; }

extern "C" bool fn_02e677b0(void* p) { return false; }

extern "C" bool fn_02e677bc(void* p) { return false; }

extern "C" bool fn_02e677c8(void* p) { return false; }

extern "C" bool fn_02e677d8(void* p) { return false; }

extern "C" bool fn_02e677e4(void* p) { return false; }

extern "C" bool fn_02e677f4(void* p) { return false; }

extern "C" void* fn_02e677fc(void* p, unsigned v) {
    *(unsigned*)((char*)p + 12) = v;
    return (char*)p + 4;
}

extern "C" void fn_02e67808(void*, void* q) { *(int*)((char*)q + 0) = 0; }

extern "C" unsigned fn_02e67814(void* p) { return *(unsigned*)((char*)p + 8); }

typedef void (*Action)(void*, void*);

extern "C" void fn_02e67840(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[11])(target, *(void**)(self + 4));
    *(int*)(self + 12) += 1;
}

extern "C" void fn_02e6788c(void* p) {
    char* self = (char*)p;
    void* target = *(void**)(self + 8);
    ((Action)(*(void* const* const*)((char*)target + 8))[13])(target, *(void**)(self + 4));
    *(int*)(self + 12) = 0;
    __schedule_barrier();
    *(int*)(self + 8) = 0;
}

// Observed behavior: write a 32-bit word. Original type and symbol names are unknown.
extern "C" void fn_02e6898c(unsigned* destination, unsigned value) { *destination = value; }
