#include "botw/teardown.h"

extern "C" void fn_03a28f80(void* object, unsigned flags);

extern "C" void fn_03a2a1bc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}

extern "C" void fn_03a2a31c(void* p) { *((unsigned char*)p + 62) = 0; }

extern "C" void fn_03a2a4ac(void* p, unsigned v) { *(unsigned*)((char*)p + 80) = v; }

extern "C" void fn_03a2a4b4(void* p, unsigned v) { *(unsigned*)((char*)p + 84) = v; }

extern "C" void fn_03a2b0d4(void* p) { *((unsigned char*)p + 62) = 1; }

extern "C" void fn_03a2b0e0(void* object, float x) {
    *(float*)((char*)object + 32) = x;
    *(float*)((char*)object + 36) = x;
}

extern "C" void fn_03a2b0ec(void* p) { *((unsigned char*)p + 64) = 2; }

extern "C" void fn_03a2b0f8(char* self) {
    if (*(unsigned char*)(self + 64) != 2)
        *(unsigned char*)(self + 64) = 1;
}

extern "C" void fn_03a2b240(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_03a28f80, 0, 0>(object, release_flags);
}

typedef int s32;

namespace {
struct ObjectView {
    unsigned char padding_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03a26258(void*);

extern "C" void fn_03a2706c(void*, void*, void*, void*);

extern "C" s32 data_1035baf0;

extern "C" void* fn_03a2b294(void* object, void* a, void* b, void* c) {
    void* result = object;
    if ((result != 0) || (result = fn_0308e578(0x3CU), ((result == 0) == 0))) {
        fn_03a26258(result);
        ((ObjectView*)result)->vtable = &data_1035baf0;
        fn_03a2706c(result, a, b, c);
    }
    return result;
}
