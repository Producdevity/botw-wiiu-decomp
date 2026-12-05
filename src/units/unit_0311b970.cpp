#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_0311b5a4(void* p) { return true; }

extern "C" bool fn_0311c0a4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_0311c0e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0311c0f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0311c100(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0311c10c(void* p) { return false; }

extern "C" bool fn_0311c114(void* p) { return false; }

extern "C" bool fn_0311c124(void* p) { return false; }

extern "C" bool fn_0311c12c(void* p) { return false; }

extern "C" bool fn_0311c134(void* p) { return true; }

extern "C" void* fn_0311c140(void*, void*) { return 0; }

extern "C" int fn_0311c148(const void*) { return 0; }

extern "C" bool fn_0311c150(void* p) { return true; }

extern "C" void* fn_0311c158(const void*) { return 0; }

extern "C" bool fn_0311c160(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0311c174(void*) {}

extern "C" void* fn_0311c178(const void*, unsigned int) { return 0; }

extern "C" bool fn_0311c4c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049014c, data_10492600, data_10282c74, Token,
                            data_10485ed4, data_10486d3c, data_10282c64, Token, data_10485ed0,
                            data_10486d38, data_10282c54);

extern "C" bool fn_0311c4cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0311c5b0(void* storage) {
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

extern "C" void fn_0311c6b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
