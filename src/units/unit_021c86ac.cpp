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

extern "C" void* fn_021c8020(void* storage) {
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

extern "C" void* fn_021c6b5c(void*, const void*);

extern "C" unsigned char data_100448e8[];

extern "C" void* fn_021c8060(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021c6b5c(storage, a);
    *(const void**)((char*)storage + 12) = data_100448e8;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_021c6bec(void* object, unsigned flags);

extern "C" void fn_021c80cc(void* object, unsigned flags) {
    teardown::destroy<fn_021c6bec, 0, 0>(object, flags);
}

extern "C" bool fn_021c8dc4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021c8dd0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021c8ddc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021c8de8(void*) { return false; }

extern "C" bool fn_021c8df0(void*) { return false; }

extern "C" bool fn_021c8df8(void* p) { return true; }

extern "C" bool fn_021c8e00(void* p) { return false; }

extern "C" bool fn_021c8e08(void* p) { return false; }

extern "C" bool fn_021c8e10(void*) { return true; }

extern "C" void fn_021c8e18(void*) {}

extern "C" void* fn_021c8e1c(void*, void*) { return 0; }

extern "C" int fn_021c8e24(const void*) { return 0; }

extern "C" bool fn_021c8e2c(void*, void*, void*) { return true; }

extern "C" void* fn_021c8e34(const void*) { return 0; }

extern "C" bool fn_021c8e3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021c8e50(void*) {}

extern "C" void* fn_021c8e54(const void*, unsigned int) { return 0; }

extern "C" bool fn_021c8e5c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104885c8, data_104885cc, data_100446b0, Pointer,
                            data_104885c0, data_104885c4, data_100446a0, Pointer, data_10485ed4,
                            data_10486d3c, data_10044690, Pointer, data_10485ed0, data_10486d38,
                            data_10044680);

extern "C" bool fn_021c8e64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
