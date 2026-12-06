#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02b9dfc4(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_02b9e270(void* p) { *((unsigned char*)p + 0) = 0; }

typedef int s32;

typedef float f32;

extern "C" void* fn_02c0378c(void* holder);

namespace {
struct Source {
    unsigned char unknown_0[0x9A8];
    f32 x;
    f32 y;
    f32 z;
};

struct Object {
    unsigned char unknown_0[0x10];
    unsigned char holder[0x40];
    f32 x;
    f32 y;
    f32 z;
};
} // namespace

extern "C" void fn_02b9e27c(void* object_ptr, void* unused) {
    Object* object = (Object*)object_ptr;
    Source* source = (Source*)fn_02c0378c(object->holder);
    if (source != 0) {
        object->x = source->x;
        object->y = source->y;
        object->z = source->z;
    }
}

extern "C" bool fn_02b9e40c(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02b9e424(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02e5c0fc(int);

extern "C" void fn_02b9e62c(int value) { fn_02e5c0fc(value); }

extern "C" bool fn_02b9f808(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02b9f814(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02b9f820(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02b9f82c(void* p) { return false; }

extern "C" bool fn_02b9f834(void* p) { return false; }

extern "C" bool fn_02b9f83c(void* p) { return true; }

extern "C" bool fn_02b9f844(void* p) { return false; }

extern "C" bool fn_02b9f84c(void* p) { return false; }

extern "C" bool fn_02b9f854(void* p) { return true; }

extern "C" void* fn_02b9f860(void*, void*) { return 0; }

extern "C" int fn_02b9f868(const void*) { return 0; }

extern "C" bool fn_02b9f870(void* p) { return true; }

extern "C" void* fn_02b9f878(const void*) { return 0; }

extern "C" bool fn_02b9f880(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02b9f894(void*) {}

extern "C" void* fn_02b9f898(const void*, unsigned int) { return 0; }

extern "C" bool fn_02b9f8a0(void*, const void*) { return true; }

extern "C" bool fn_02b9f8a8(void* p) { return false; }

extern "C" bool fn_02b9f8b0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbf0, data_10490548, data_101b3674, Pointer,
                            data_1048fbdc, data_10490534, data_101b3664, Pointer, data_10485ed4,
                            data_10486d3c, data_101b3654, Pointer, data_10485ed0, data_10486d38,
                            data_101b3644);

extern "C" bool fn_02b9f8b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
