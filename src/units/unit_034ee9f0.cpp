#include "botw/byte_flags.h"

extern "C" void fn_034ede48(void* object, void* other) {
    if (other) {
        *(int*)other = *(int*)((char*)object + 56);
    }
}

extern "C" unsigned fn_034ede5c(void* p) { return *(unsigned*)((char*)p + 64); }

extern "C" unsigned fn_034ede64(void* p) { return *(unsigned*)((char*)p + 68); }

extern "C" unsigned fn_034ede6c(void* p) { return *(unsigned*)((char*)p + 72); }

extern "C" unsigned fn_034ede74(void* p) { return *(unsigned*)((char*)p + 76); }

extern "C" unsigned int fn_037e5f50(const ByteFlags* object);

extern "C" unsigned int fn_034edfa0(char* value) {
    return fn_037e5f50((const ByteFlags*)(value + 160));
}

typedef int s32;

extern "C" int fn_037fbff0(void);

namespace {
struct Owner {
    char unknown_0[0x50];
    void* object;
};
struct VtableSlotCallTarget {
    char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_034ee3cc(void* owner) {
    VtableSlotCallTarget* object;

    if ((void*)((Owner*)owner)->object != 0) {
        fn_037fbff0();
        object = static_cast<VtableSlotCallTarget*>(static_cast<Owner*>(owner)->object);
        ((s32 (*)(void*))(object->vtable)[9])(object);
        ((Owner*)owner)->object = 0;
        fn_037fbff0();
    }
}
