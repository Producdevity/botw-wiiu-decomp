#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023016ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1007e734[];

extern "C" void* fn_02301740(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1007e734;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" unsigned data_104b6278;

extern "C" float data_104b627c;

extern "C" float data_104b6280;

extern "C" unsigned data_104b6284;

extern "C" const float data_1007e72c;

extern "C" const float data_1007e730;

extern "C" void fn_023019d0() {
    data_104b6278 = 0;
    data_104b627c = data_1007e72c;
    data_104b6280 = data_1007e730;
    data_104b6284 = 0x8004efu;
}

extern "C" bool fn_02301a10(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02301a54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02301a60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02301a6c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02301a78(void*) { return false; }

extern "C" bool fn_02301a80(void*) { return false; }

extern "C" bool fn_02301a88(void*, void*) { return true; }

extern "C" void fn_02301a94(void*) {}

extern "C" bool fn_02301a98(void* p) { return false; }

extern "C" bool fn_02301aa0(void* p) { return false; }

extern "C" bool fn_02301aa8(void*) { return true; }

extern "C" void fn_02301ab0(void*) {}

extern "C" void* fn_02301ab4(void*, void*) { return 0; }

extern "C" int fn_02301abc(const void*) { return 0; }

extern "C" bool fn_02301ac4(void*, void*, void*) { return true; }

extern "C" void* fn_02301acc(const void*) { return 0; }

extern "C" bool fn_02301ad4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02301ae8(void*) {}

extern "C" void* fn_02301aec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02301c88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489b68, data_10489b6c, data_1007e708, Token,
                            data_10485ed4, data_10486d3c, data_1007e6f8, Token, data_10485ed0,
                            data_10486d38, data_1007e6e8);

extern "C" bool fn_02301c90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
