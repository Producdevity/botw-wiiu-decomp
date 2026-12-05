#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1004be94;

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

struct Vector3;

extern "C" Vector3* fn_03793f2c(Vector3*);

extern "C" void* fn_021e670c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = &data_1004be94;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(24);
    if (member) {
        *(unsigned*)((char*)member + 0) = 0;
        *(unsigned*)((char*)member + 4) = 0;
        *(unsigned*)((char*)member + 8) = 0;
        *(unsigned*)((char*)member + 12) = 0;
        *(unsigned*)((char*)member + 16) = 0;
        *(unsigned*)((char*)member + 20) = 0;
    }
    fn_03793f2c((Vector3*)((char*)storage + 40));
    if (!((char*)storage + 52))
        fn_0308e578(12);
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e67bc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021e6810(void* p) { return true; }

extern "C" unsigned data_104aabe0;

extern "C" float data_104aabe4;

extern "C" float data_104aabe8;

extern "C" unsigned data_104aabec;

extern "C" const float data_1004be8c;

extern "C" const float data_1004be90;

extern "C" void fn_021e6c60() {
    data_104aabe0 = 0;
    data_104aabe4 = data_1004be8c;
    data_104aabe8 = data_1004be90;
    data_104aabec = 0x8004efu;
}

extern "C" bool fn_021e6ca0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021e6ce4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e6cf0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e6cfc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e6d08(void* p) { return false; }

extern "C" bool fn_021e6d10(void* p) { return false; }

extern "C" bool fn_021e6d18(void* p) { return true; }

extern "C" bool fn_021e6d20(void* p) { return false; }

extern "C" bool fn_021e6d28(void* p) { return false; }

extern "C" bool fn_021e6d30(void* p) { return true; }

extern "C" void* fn_021e6d3c(void*, void*) { return 0; }

extern "C" int fn_021e6d44(const void*) { return 0; }

extern "C" bool fn_021e6d4c(void* p) { return true; }

extern "C" void* fn_021e6d54(const void*) { return 0; }

extern "C" bool fn_021e6d5c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e6d70(void*) {}

extern "C" void* fn_021e6d74(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e6f0c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488838, data_10488834, data_1004be18, Token,
                            data_10485ed4, data_10486d3c, data_1004be08, Token, data_10485ed0,
                            data_10486d38, data_1004bdf8);

extern "C" bool fn_021e6f14(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
