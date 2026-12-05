#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02139970(void* object, unsigned flags);

extern "C" void fn_02138644(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02139970, 0, 0>(object, release_flags);
}

extern "C" bool fn_02139324(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02139368(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02139374(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02139380(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0213938c(void* p) { return false; }

extern "C" bool fn_02139394(void* p) { return false; }

extern "C" bool fn_0213939c(void* p) { return true; }

extern "C" bool fn_021393a4(void* p) { return false; }

extern "C" bool fn_021393ac(void* p) { return false; }

extern "C" bool fn_021393b4(void* p) { return true; }

extern "C" void* fn_021393c0(void*, void*) { return 0; }

extern "C" int fn_021393c8(const void*) { return 0; }

extern "C" bool fn_021393d0(void* p) { return true; }

extern "C" void* fn_021393d8(const void*) { return 0; }

extern "C" bool fn_021393e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021393f4(void*) {}

extern "C" void* fn_021393f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02139740(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02139748(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487bc4, data_10487bc8, data_1002a3a0, Pointer,
                            data_10487bbc, data_10487bc0, data_1002a390, Pointer, data_10485ed4,
                            data_10486d3c, data_1002a380, Pointer, data_10485ed0, data_10486d38,
                            data_1002a370);

extern "C" bool fn_02139788(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
