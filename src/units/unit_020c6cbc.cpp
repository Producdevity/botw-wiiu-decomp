#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10017c28;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_020c5dec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_10017c28;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(36);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
        *(unsigned*)((char*)member + 24) = 0;
        *(unsigned*)((char*)member + 28) = 0;
        *(unsigned*)((char*)member + 32) = 0;
    }
    *(unsigned*)((char*)storage + 52) = 1;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020c5e98(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020c5eec(void* p) { return true; }

extern "C" bool fn_020c6ee4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020c6f28(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020c6f34(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020c6f40(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020c6f4c(void* p) { return false; }

extern "C" bool fn_020c6f54(void* p) { return false; }

extern "C" bool fn_020c6f5c(void* p) { return true; }

extern "C" bool fn_020c6f64(void* p) { return false; }

extern "C" bool fn_020c6f6c(void* p) { return false; }

extern "C" bool fn_020c6f74(void* p) { return true; }

extern "C" void* fn_020c6f80(void*, void*) { return 0; }

extern "C" int fn_020c6f88(const void*) { return 0; }

extern "C" bool fn_020c6f90(void* p) { return true; }

extern "C" void* fn_020c6f98(const void*) { return 0; }

extern "C" bool fn_020c6fa0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020c6fb4(void*) {}

extern "C" void* fn_020c6fb8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020c7150(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104873c4, data_104873c8, data_10017b4c, Token,
                            data_10485ed4, data_10486d3c, data_10017b3c, Token, data_10485ed0,
                            data_10486d38, data_10017b2c);

extern "C" bool fn_020c7158(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
