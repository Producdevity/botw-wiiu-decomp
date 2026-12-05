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

extern "C" void* fn_021b48e8(void* storage) {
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

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10040ca4[];

extern "C" void* fn_021b4928(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10040ca4;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021b4998(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021b49ec(void*, void*) { return true; }

extern "C" bool fn_021b5a14(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_021b5a58(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021b5a64(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021b5a70(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021b5a7c(void*) { return false; }

extern "C" bool fn_021b5a84(void*) { return false; }

extern "C" bool fn_021b5a8c(void* p) { return true; }

extern "C" bool fn_021b5a94(void* p) { return false; }

extern "C" bool fn_021b5a9c(void* p) { return false; }

extern "C" bool fn_021b5aa4(void*) { return true; }

extern "C" void fn_021b5aac(void*) {}

extern "C" void* fn_021b5ab0(void*, void*) { return 0; }

extern "C" int fn_021b5ab8(const void*) { return 0; }

extern "C" bool fn_021b5ac0(void*, void*, void*) { return true; }

extern "C" void* fn_021b5ac8(const void*) { return 0; }

extern "C" bool fn_021b5ad0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021b5ae4(void*) {}

extern "C" void* fn_021b5ae8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021b5c80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488454, data_10488458, data_10040a5c, Token,
                            data_10485ed4, data_10486d3c, data_10040a4c, Token, data_10485ed0,
                            data_10486d38, data_10040a3c);

extern "C" bool fn_021b5c88(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
