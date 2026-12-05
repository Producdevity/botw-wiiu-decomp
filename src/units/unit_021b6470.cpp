#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_021b5d44(void* storage) {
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

extern "C" void fn_021b5e10(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b5e64(void* p) { return true; }

extern "C" bool fn_021b6dfc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021b6e40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b6e4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b6e58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b6e64(void* p) { return false; }

extern "C" bool fn_021b6e6c(void* p) { return false; }

extern "C" bool fn_021b6e74(void* p) { return true; }

extern "C" bool fn_021b6e7c(void* p) { return false; }

extern "C" bool fn_021b6e84(void* p) { return false; }

extern "C" bool fn_021b6e8c(void* p) { return true; }

extern "C" void* fn_021b6e98(void*, void*) { return 0; }

extern "C" int fn_021b6ea0(const void*) { return 0; }

extern "C" bool fn_021b6ea8(void* p) { return true; }

extern "C" void* fn_021b6eb0(const void*) { return 0; }

extern "C" bool fn_021b6eb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b6ecc(void*) {}

extern "C" void* fn_021b6ed0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b7068(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488484, data_10488488, data_10040dc4, Token,
                            data_10485ed4, data_10486d3c, data_10040db4, Token, data_10485ed0,
                            data_10486d38, data_10040da4);

extern "C" bool fn_021b7070(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
