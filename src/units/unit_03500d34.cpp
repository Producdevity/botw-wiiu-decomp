#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102d1828;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03500a9c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d1828;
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

extern "C" void fn_03500b30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03500bbc(void* p) { return true; }

extern "C" unsigned data_105558f8;

extern "C" float data_105558fc;

extern "C" float data_10555900;

extern "C" unsigned data_10555904;

extern "C" const float data_102d1820;

extern "C" const float data_102d1824;

extern "C" void fn_03500d34() {
    data_105558f8 = 0;
    data_105558fc = data_102d1820;
    data_10555900 = data_102d1824;
    data_10555904 = 0x8004efu;
}

extern "C" bool fn_03500d74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03500d80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03500d8c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03500d98(void* p) { return false; }

extern "C" bool fn_03500da0(void* p) { return false; }

extern "C" bool fn_03500db0(void* p) { return false; }

extern "C" bool fn_03500db8(void* p) { return false; }

extern "C" bool fn_03500dc0(void* p) { return true; }

extern "C" void* fn_03500dcc(void*, void*) { return 0; }

extern "C" int fn_03500dd4(const void*) { return 0; }

extern "C" bool fn_03500ddc(void* p) { return true; }

extern "C" void* fn_03500de4(const void*) { return 0; }

extern "C" bool fn_03500dec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03500e00(void*) {}

extern "C" void* fn_03500e04(const void*, unsigned int) { return 0; }

extern "C" bool fn_03500fc0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd54, data_10494000, data_102d1808, Token,
                            data_10485ed4, data_10486d3c, data_102d17f8, Token, data_10485ed0,
                            data_10486d38, data_102d17e8);

extern "C" bool fn_03500fc8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
