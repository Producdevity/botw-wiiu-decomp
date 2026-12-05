#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102d1d7c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03502958(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d1d7c;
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

extern "C" void fn_035029ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03502ac0(void* p) { return true; }

extern "C" unsigned data_10555938;

extern "C" float data_1055593c;

extern "C" float data_10555940;

extern "C" unsigned data_10555944;

extern "C" const float data_102d1d74;

extern "C" const float data_102d1d78;

extern "C" void fn_03502c38() {
    data_10555938 = 0;
    data_1055593c = data_102d1d74;
    data_10555940 = data_102d1d78;
    data_10555944 = 0x8004efu;
}

extern "C" bool fn_03502c78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03502c84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03502c90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03502c9c(void* p) { return false; }

extern "C" bool fn_03502ca4(void* p) { return false; }

extern "C" bool fn_03502cb4(void* p) { return false; }

extern "C" bool fn_03502cbc(void* p) { return false; }

extern "C" bool fn_03502cc4(void* p) { return true; }

extern "C" void* fn_03502cd0(void*, void*) { return 0; }

extern "C" int fn_03502cd8(const void*) { return 0; }

extern "C" bool fn_03502ce0(void* p) { return true; }

extern "C" void* fn_03502ce8(const void*) { return 0; }

extern "C" bool fn_03502cf0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03502d04(void*) {}

extern "C" void* fn_03502d08(const void*, unsigned int) { return 0; }

extern "C" bool fn_03502ec4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fdc0, data_10494048, data_102d1d58, Token,
                            data_10485ed4, data_10486d3c, data_102d1d48, Token, data_10485ed0,
                            data_10486d38, data_102d1d38);

extern "C" bool fn_03502ecc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
