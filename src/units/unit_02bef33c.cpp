#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02beaf20(void* storage) {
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

extern "C" void fn_02beb5c0(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" void fn_02bebbfc(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

extern "C" bool fn_02bebc0c(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) == 0;
}

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02bebc24(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02bebe78(void* object) {
    *(float*)((char*)object + 192) = *(float*)((char*)object + 196);
}

extern "C" bool fn_02bedf34(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" bool fn_02bef5e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bef5f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bef600(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bef60c(void* p) { return false; }

extern "C" bool fn_02bef614(void* p) { return false; }

extern "C" bool fn_02bef61c(void* p) { return true; }

extern "C" bool fn_02bef624(void* p) { return false; }

extern "C" bool fn_02bef62c(void* p) { return false; }

extern "C" bool fn_02bef634(void* p) { return true; }

extern "C" void* fn_02bef640(void*, void*) { return 0; }

extern "C" int fn_02bef648(const void*) { return 0; }

extern "C" bool fn_02bef650(void* p) { return true; }

extern "C" void* fn_02bef658(const void*) { return 0; }

extern "C" bool fn_02bef660(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bef674(void*) {}

extern "C" void* fn_02bef678(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bef680(void*, const void*) { return true; }

extern "C" bool fn_02bef68c(void* p) { return false; }

extern "C" bool fn_02bef694(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fcd4, data_10490620, data_101bc144, Pointer,
                            data_1048fbdc, data_10490534, data_101bc134, Pointer, data_10485ed4,
                            data_10486d3c, data_101bc124, Pointer, data_10485ed0, data_10486d38,
                            data_101bc114);

extern "C" bool fn_02bef69c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
