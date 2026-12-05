#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_024531a0(void* storage) {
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02453260(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02453790(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245379c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024537a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024537b4(void* p) { return false; }

extern "C" bool fn_024537bc(void* p) { return false; }

extern "C" bool fn_024537c4(void* p) { return true; }

extern "C" bool fn_024537cc(void* p) { return false; }

extern "C" bool fn_024537d4(void* p) { return false; }

extern "C" bool fn_024537dc(void* p) { return true; }

extern "C" void* fn_024537e8(void*, void*) { return 0; }

extern "C" int fn_024537f0(const void*) { return 0; }

extern "C" bool fn_024537f8(void* p) { return true; }

extern "C" void* fn_02453800(const void*) { return 0; }

extern "C" bool fn_02453808(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245381c(void*) {}

extern "C" void* fn_02453820(const void*, unsigned int) { return 0; }

extern "C" bool fn_02453828(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aed4, data_1048aed8, data_100b99c8, Token,
                            data_10485ed4, data_10486d3c, data_100b99b8, Token, data_10485ed0,
                            data_10486d38, data_100b99a8);

extern "C" bool fn_02453830(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
