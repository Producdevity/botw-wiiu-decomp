#include "botw/runtime_type_chain.h"

namespace {
struct InferredObject {
    unsigned char unknown_0[92];
    unsigned int value;
};
} // namespace

extern "C" unsigned int fn_0318fe70(const void* raw) {
    const InferredObject* object = static_cast<const InferredObject*>(raw);
    return (static_cast<unsigned int>(object->value) & 0x1u);
}

typedef int s32;

extern "C" void fn_0318ff00(void*);

extern "C" void fn_03192288(void*);

namespace {
struct VtableSlotCallTarget {
    char unknown_0[0x30];
    void* const* vtable;
};
} // namespace

extern "C" void fn_0318ff5c(void* object) {
    fn_03192288(object);
    reinterpret_cast<s32 (*)(void*, void*)>(static_cast<VtableSlotCallTarget*>(object)->vtable[9])(
        object, object);
    fn_0318ff00(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d5c, data_10490d24, data_1028bf9c, Token,
                            data_10485d48, data_10490d34, data_1028bf8c, Token, data_10485d44,
                            data_10490d30, data_1028bf5c);

extern "C" bool fn_031903a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03190464(int index, int count, int* previous, int* next, int* current,
                            int* following) {
    int nextIndex;

    if (index == 0) {
        *previous = 0;
        *next = 1;
        *current = 0;
        *following = 2;
        return;
    }
    nextIndex = index + 1;
    *previous = index - 1;
    *next = nextIndex;
    *current = index;
    if (index < count - 1) {
        nextIndex = index + 2;
    }
    *following = nextIndex;
}

extern "C" unsigned data_1054ba6c;

extern "C" float data_1054ba70;

extern "C" float data_1054ba74;

extern "C" unsigned data_1054ba78;

extern "C" const float data_1028c018;

extern "C" const float data_1028c01c;

extern "C" void fn_03191948() {
    data_1054ba6c = 0;
    data_1054ba70 = data_1028c018;
    data_1054ba74 = data_1028c01c;
    data_1054ba78 = 0x8004efu;
}
