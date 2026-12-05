#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0233b6e4(void* p) { return (char*)p + 32; }

extern "C" int data_10088750;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0233c094(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0233b6ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0233c094(storage, a);
    *(const void**)((char*)storage + 12) = &data_10088750;
    *(int*)((char*)storage + 48) = 0;
    void* field = (char*)storage + 48;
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

extern "C" void fn_0233c12c(void* object, unsigned flags);

extern "C" void fn_0233b78c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0233c12c, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104b9940;

extern "C" float data_104b9944;

extern "C" float data_104b9948;

extern "C" unsigned data_104b994c;

extern "C" const float data_10088748;

extern "C" const float data_1008874c;

extern "C" void fn_0233bae8() {
    data_104b9940 = 0;
    data_104b9944 = data_10088748;
    data_104b9948 = data_1008874c;
    data_104b994c = 0x8004efu;
}

extern "C" bool fn_0233bb28(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0233bb6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0233bb78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0233bb84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0233bb90(void* p) { return false; }

extern "C" bool fn_0233bb98(void* p) { return false; }

extern "C" bool fn_0233bba0(void* p) { return true; }

extern "C" bool fn_0233bba8(void* p) { return false; }

extern "C" bool fn_0233bbb0(void* p) { return false; }

extern "C" bool fn_0233bbb8(void* p) { return true; }

extern "C" void* fn_0233bbc4(void*, void*) { return 0; }

extern "C" int fn_0233bbcc(const void*) { return 0; }

extern "C" bool fn_0233bbd4(void* p) { return true; }

extern "C" void* fn_0233bbdc(const void*) { return 0; }

extern "C" bool fn_0233bbe4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0233bbf8(void*) {}

extern "C" void* fn_0233bbfc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0233bf44(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489ee4, data_10489ee8, data_10088710, Pointer,
                            data_10489edc, data_10489ee0, data_10088700, Pointer, data_10489ecc,
                            data_10489ed0, data_100886f0, Token, data_10485ed4, data_10486d3c,
                            data_100886e0, Token, data_10485ed0, data_10486d38, data_100886d0);

extern "C" bool fn_0233bf4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
