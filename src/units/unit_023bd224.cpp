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

extern "C" void* fn_023bc294(void* storage) {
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

extern "C" void fn_023bc3e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023bc434(void* p) { return true; }

extern "C" bool fn_023bd298(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_023bd2dc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023bd320(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023bd364(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023bd370(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023bd37c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023bd388(void* p) { return false; }

extern "C" bool fn_023bd390(void* p) { return false; }

extern "C" bool fn_023bd398(void* p) { return true; }

extern "C" bool fn_023bd3a0(void* p) { return false; }

extern "C" bool fn_023bd3a8(void* p) { return false; }

extern "C" bool fn_023bd3b0(void* p) { return true; }

extern "C" void* fn_023bd3bc(void*, void*) { return 0; }

extern "C" int fn_023bd3c4(const void*) { return 0; }

extern "C" bool fn_023bd3cc(void* p) { return true; }

extern "C" void* fn_023bd3d4(const void*) { return 0; }

extern "C" bool fn_023bd3dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023bd3f0(void*) {}

extern "C" void* fn_023bd3f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023bd8ac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a6b0, data_1048a6ac, data_100a0080, Token,
                            data_10485ed4, data_10486d3c, data_100a0070, Token, data_10485ed0,
                            data_10486d38, data_100a0060);

extern "C" bool fn_023bd8b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
