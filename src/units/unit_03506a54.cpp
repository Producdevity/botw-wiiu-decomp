#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102d2988;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_035055d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d2988;
    void* member = (char*)storage + 16;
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

extern "C" void fn_0350566c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_035068dc(void* p) { return true; }

extern "C" unsigned data_105559c8;

extern "C" float data_105559cc;

extern "C" float data_105559d0;

extern "C" unsigned data_105559d4;

extern "C" const float data_102d2980;

extern "C" const float data_102d2984;

extern "C" void fn_03506a54() {
    data_105559c8 = 0;
    data_105559cc = data_102d2980;
    data_105559d0 = data_102d2984;
    data_105559d4 = 0x8004efu;
}

extern "C" bool fn_03506a94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03506aa0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03506aac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03506ab8(void* p) { return false; }

extern "C" bool fn_03506ac0(void* p) { return false; }

extern "C" bool fn_03506ad0(void* p) { return false; }

extern "C" bool fn_03506ad8(void* p) { return false; }

extern "C" bool fn_03506ae0(void* p) { return true; }

extern "C" void* fn_03506aec(void*, void*) { return 0; }

extern "C" int fn_03506af4(const void*) { return 0; }

extern "C" bool fn_03506afc(void* p) { return true; }

extern "C" void* fn_03506b04(const void*) { return 0; }

extern "C" bool fn_03506b0c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03506b20(void*) {}

extern "C" void* fn_03506b24(const void*, unsigned int) { return 0; }

extern "C" bool fn_03506ce0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104900e8, data_10494068, data_102d26a4, Token,
                            data_10485ed4, data_10486d3c, data_102d2694, Token, data_10485ed0,
                            data_10486d38, data_102d2684);

extern "C" bool fn_03506ce8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
