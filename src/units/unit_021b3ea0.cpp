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

extern "C" void* fn_021b37a8(void* storage) {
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

extern "C" void fn_021b385c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b38b0(void*, void*) { return true; }

extern "C" bool fn_021b45b8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021b45fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b4608(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b4614(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b4620(void*) { return false; }

extern "C" bool fn_021b4628(void*) { return false; }

extern "C" bool fn_021b4630(void* p) { return true; }

extern "C" bool fn_021b4638(void* p) { return false; }

extern "C" bool fn_021b4640(void* p) { return false; }

extern "C" bool fn_021b4648(void*) { return true; }

extern "C" void fn_021b4650(void*) {}

extern "C" void* fn_021b4654(void*, void*) { return 0; }

extern "C" int fn_021b465c(const void*) { return 0; }

extern "C" bool fn_021b4664(void*, void*, void*) { return true; }

extern "C" void* fn_021b466c(const void*) { return 0; }

extern "C" bool fn_021b4674(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b4688(void*) {}

extern "C" void* fn_021b468c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b4824(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048844c, data_10488450, data_100406dc, Token,
                            data_10485ed4, data_10486d3c, data_100406cc, Token, data_10485ed0,
                            data_10486d38, data_100406bc);

extern "C" bool fn_021b482c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
