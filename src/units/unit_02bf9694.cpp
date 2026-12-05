#include "botw/ghs_intrinsics.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02bf7f88(void* storage) {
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

extern "C" void fn_02bf817c(void* p) { *((unsigned char*)p + 0) = 0; }

struct Flags_02bf8188 {
    unsigned short unknown : 15;
    unsigned short active : 1;
};

extern "C" const float data_101bcec4;

extern "C" void fn_02bf817c(void* p);

extern "C" void* fn_02c0378c(void* holder);

extern "C" void fn_02bf8188(void* self) {
    char* object = (char*)self;
    *(int*)(object + 0x28) = 3;
    fn_02bf817c(object + 0xc0);
    *(float*)(object + 0x70) = data_101bcec4;
    char* target = (char*)fn_02c0378c(object + 0x10);
    if (target != 0) {
        ((Flags_02bf8188*)(target + 0xcac))->active = 0;
    }
}

extern "C" void fn_02bf81e0(void* context);

extern "C" void fn_02bf82a0(void* context);

extern "C" void fn_02bf835c(void* context) {
    __schedule_barrier();
    fn_02bf81e0(context);
    fn_02bf82a0(context);
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02bf8458(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" bool fn_02bf87b4(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" bool fn_02bf9940(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bf994c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bf9958(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bf9964(void* p) { return false; }

extern "C" bool fn_02bf996c(void* p) { return false; }

extern "C" bool fn_02bf9974(void* p) { return true; }

extern "C" bool fn_02bf997c(void* p) { return false; }

extern "C" bool fn_02bf9984(void* p) { return false; }

extern "C" bool fn_02bf998c(void* p) { return true; }

extern "C" void* fn_02bf9998(void*, void*) { return 0; }

extern "C" int fn_02bf99a0(const void*) { return 0; }

extern "C" bool fn_02bf99a8(void* p) { return true; }

extern "C" void* fn_02bf99b0(const void*) { return 0; }

extern "C" bool fn_02bf99b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bf99cc(void*) {}

extern "C" void* fn_02bf99d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bf99d8(void*, const void*) { return true; }

extern "C" bool fn_02bf99e0(void* p) { return true; }

extern "C" bool fn_02bf99ec(void* p) { return false; }

extern "C" bool fn_02bf99f4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fce0, data_10490630, data_101bceb4, Pointer,
                            data_1048fbdc, data_10490534, data_101bcea4, Pointer, data_10485ed4,
                            data_10486d3c, data_101bce94, Pointer, data_10485ed0, data_10486d38,
                            data_101bce84);

extern "C" bool fn_02bf99fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
