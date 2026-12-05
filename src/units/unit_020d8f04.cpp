#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_020d6214(void* object) {
    *(char**)((char*)object + 188) = (char*)object + 104;
    return 1;
}

namespace {
struct InferredInner {
    float value;
};

struct InferredObject {
    unsigned char padding_0[64];
    InferredInner* inner;
};
} // namespace

extern "C" float fn_020d6a38(const InferredObject* object) { return object->inner->value; }

extern "C" bool fn_020d98d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020d98dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020d98e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020d98f4(void* p) { return false; }

extern "C" bool fn_020d98fc(void* p) { return false; }

extern "C" bool fn_020d9904(void* p) { return true; }

extern "C" bool fn_020d990c(void* p) { return false; }

extern "C" bool fn_020d9914(void* p) { return false; }

extern "C" bool fn_020d991c(void* p) { return true; }

extern "C" void* fn_020d9928(void*, void*) { return 0; }

extern "C" int fn_020d9930(const void*) { return 0; }

extern "C" bool fn_020d9938(void* p) { return true; }

extern "C" void* fn_020d9940(const void*) { return 0; }

extern "C" bool fn_020d9948(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020d995c(void*) {}

extern "C" void* fn_020d9960(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d9968(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_020d9970(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875e0, data_104875dc, data_1001a8e0, Token,
                            data_10485ed4, data_10486d3c, data_1001a898, Token, data_10485ed0,
                            data_10486d38, data_1001a888);

extern "C" bool fn_020d99b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
