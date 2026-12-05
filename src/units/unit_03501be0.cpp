#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102d1ac0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03501818(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d1ac0;
    *(int*)((char*)storage + 16) = 0;
    void* field = (char*)storage + 16;
    void* member = (char*)field + 4;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_035018b8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0350194c(void* p) { return true; }

extern "C" unsigned data_10555918;

extern "C" float data_1055591c;

extern "C" float data_10555920;

extern "C" unsigned data_10555924;

extern "C" const float data_102d1ab8;

extern "C" const float data_102d1abc;

extern "C" void fn_03501be0() {
    data_10555918 = 0;
    data_1055591c = data_102d1ab8;
    data_10555920 = data_102d1abc;
    data_10555924 = 0x8004efu;
}

extern "C" bool fn_03501c20(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_03501c64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03501c70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03501c7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03501c88(void* p) { return false; }

extern "C" bool fn_03501c90(void* p) { return false; }

extern "C" bool fn_03501ca0(void* p) { return false; }

extern "C" bool fn_03501ca8(void* p) { return false; }

extern "C" bool fn_03501cb0(void* p) { return true; }

extern "C" void* fn_03501cbc(void*, void*) { return 0; }

extern "C" int fn_03501cc4(const void*) { return 0; }

extern "C" bool fn_03501ccc(void* p) { return true; }

extern "C" void* fn_03501cd4(const void*) { return 0; }

extern "C" bool fn_03501cdc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03501cf0(void*) {}

extern "C" void* fn_03501cf4(const void*, unsigned int) { return 0; }

extern "C" bool fn_03502040(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd5c, data_10494010, data_102d1a98, Token,
                            data_10485ed4, data_10486d3c, data_102d1a88, Token, data_10485ed0,
                            data_10486d38, data_102d1a78);

extern "C" bool fn_03502048(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
