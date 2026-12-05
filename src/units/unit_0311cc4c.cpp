#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_0311c9a0(void* p) { return true; }

extern "C" bool fn_0311d364(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0311d370(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0311d37c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0311d388(void* p) { return false; }

extern "C" bool fn_0311d390(void* p) { return false; }

extern "C" bool fn_0311d3a0(void* p) { return false; }

extern "C" bool fn_0311d3a8(void* p) { return false; }

extern "C" bool fn_0311d3b0(void* p) { return true; }

extern "C" void* fn_0311d3bc(void*, void*) { return 0; }

extern "C" int fn_0311d3c4(const void*) { return 0; }

extern "C" bool fn_0311d3cc(void* p) { return true; }

extern "C" void* fn_0311d3d4(const void*) { return 0; }

extern "C" bool fn_0311d3dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0311d3f0(void*) {}

extern "C" void* fn_0311d3f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0311d5b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490150, data_1049261c, data_10282ff8, Token,
                            data_10485ed4, data_10486d3c, data_10282fe8, Token, data_10485ed0,
                            data_10486d38, data_10282fd8);

extern "C" bool fn_0311d5b8(const void*, const RuntimeTag* other) {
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

extern "C" void* fn_0311d674(void* storage) {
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

extern "C" void fn_0311d778(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}
