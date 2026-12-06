#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"

extern "C" void fn_03a2335c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03a235d8(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_03a235e0(void);

extern "C" char data_1035ad38;

extern "C" void fn_03a235f0(void* object) {
    void* self = object;
    if (self != 0 || (self = fn_0308e578(0xC)) != 0) {
        *(int*)((char*)self + 0) = -1;
        *(short*)((char*)self + 4) = -1;
        *(void**)((char*)self + 8) = &data_1035ad38;
        fn_03a235e0();
    }
}

extern "C" void fn_03a23640(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a24088(unsigned char* object) {
    for (;;) {
        volatile unsigned* value = reinterpret_cast<volatile unsigned*>(object + 196);
        __DCBST(value, 0);
        unsigned replacement = 0;
        unsigned old = __LWARX(value, 0);
        if (__STWCX(value, 0, replacement))
            return;
    }
}

extern "C" void fn_03a24574(void* object, int value, int index, int count, int extra) {
    *(int*)((char*)object + 24) = count;
    *(int*)((char*)object + 20) = index;
    *(int*)((char*)object + 28) = extra;
    *(int*)((char*)object + 16) = value;
}

extern "C" void fn_030dfefc(void* object, unsigned flags);

extern "C" void fn_03a25040(void* object, unsigned flags) {
    teardown::destroy<fn_030dfefc, 0, 0>(object, flags);
}

extern "C" int fn_03a25c20() { return 1; }

typedef int s32;

extern "C" void* fn_03a26830(void*, int);

extern "C" void fn_03a27554(void*);

namespace {
struct Part {
    unsigned char unknown_0[0x14];
    void* const* vtable;
};
} // namespace

extern "C" void fn_03a26a44(void* object) {
    fn_03a27554(object);
    ((s32 (*)()) static_cast<Part*>(fn_03a26830(object, 0))->vtable[51])();
}

extern "C" void fn_03a2756c(void*);

extern "C" void fn_03a26a8c(void* object) {
    fn_03a2756c(object);
    ((s32 (*)()) static_cast<Part*>(fn_03a26830(object, 0))->vtable[53])();
}

extern "C" int fn_03a26cdc(void* object) {
    return (*(unsigned char*)(*(char**)(*(char**)((char*)object + 44) + 8) + 51)) & 1;
}

extern "C" int fn_03a26cf0(void* object) {
    return (*(unsigned char*)(*(char**)(*(char**)((char*)object + 44) + 8) + 51)) & 1;
}

extern "C" int fn_03a26d04(void* object) {
    return (*(unsigned char*)(*(char**)(*(char**)((char*)object + 44) + 8) + 51)) & 1;
}
