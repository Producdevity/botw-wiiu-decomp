#include "botw/teardown.h"

extern "C" void fn_03c0eab0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03c0f1cc(int value) { return (value * 48) + 160; }

extern "C" int fn_03c0f1d8(int value) { return value * 224; }

extern "C" void fn_03c0f280(void*) {}

extern "C" int fn_03c0f2c0() { return 160; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03c0f390(void* context) {
    if (!context)
        context = fn_0308e578(24);
    if (context) {
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 18) = 0;
    }
    return context;
}

typedef int s32;

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_03c0fa78(void*);

extern "C" s32 data_103d48bc;

namespace {
struct Instance {
    char padding_0[4];
    s32* vtable;
};
} // namespace

extern "C" void* fn_03c0f520(void* object) {
    void* result;

    result = object;
    if (result == 0) {
        result = fn_0308e578(0xC4U);
    }
    if (result != 0) {
        fn_03c0fa78(result);
        ((Instance*)result)->vtable = &data_103d48bc;
    }
    return result;
}

extern "C" unsigned char fn_03c0fb3c(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 12) + 2);
}

extern "C" unsigned char fn_03c0fb48(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 12) + 1);
}

extern "C" unsigned char fn_03c0fb54(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 12) + 3);
}

extern "C" short fn_03c0fb60(void* object) { return *(short*)(*(char**)((char*)object + 12) + 4); }

extern "C" unsigned char fn_03c0ffcc(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 12) + 11);
}

extern "C" short fn_03c0ffd8(void* object) {
    return *(short*)(*(char**)(*(char**)((char*)object + 12) + 12) + 8);
}

extern "C" void fn_03c10000(void* object, int value, int index, int count) {
    *(int*)((char*)object + 12) = index;
    *(int*)((char*)object + 192) = count;
    *(int*)((char*)object + 8) = value;
}

extern "C" unsigned char fn_03c10010(void* object) {
    return *(unsigned char*)(*(char**)(*(char**)((char*)object + 12) + 12) + 2);
}

extern "C" void fn_03c100ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03c10140(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03c0eab0(void*, unsigned);

extern "C" void fn_03c105dc(void* object, int flags) {
    if (object != 0) {
        fn_03c0eab0(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
