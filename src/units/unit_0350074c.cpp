#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102d16e8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_03500294(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d16e8;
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

extern "C" void fn_03500328(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_035005d4(void* p) { return true; }

extern "C" unsigned data_105558e8;

extern "C" float data_105558ec;

extern "C" float data_105558f0;

extern "C" unsigned data_105558f4;

extern "C" const float data_102d16e0;

extern "C" const float data_102d16e4;

extern "C" void fn_0350074c() {
    data_105558e8 = 0;
    data_105558ec = data_102d16e0;
    data_105558f0 = data_102d16e4;
    data_105558f4 = 0x8004efu;
}

extern "C" bool fn_0350078c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03500798(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_035007a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_035007b0(void* p) { return false; }

extern "C" bool fn_035007b8(void* p) { return false; }

extern "C" bool fn_035007c8(void* p) { return false; }

extern "C" bool fn_035007d0(void* p) { return false; }

extern "C" bool fn_035007d8(void* p) { return true; }

extern "C" void* fn_035007e4(void*, void*) { return 0; }

extern "C" int fn_035007ec(const void*) { return 0; }

extern "C" bool fn_035007f4(void* p) { return true; }

extern "C" void* fn_035007fc(const void*) { return 0; }

extern "C" bool fn_03500804(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03500818(void*) {}

extern "C" void* fn_0350081c(const void*, unsigned int) { return 0; }

extern "C" bool fn_035009d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd50, data_10493ff8, data_102d1670, Token,
                            data_10485ed4, data_10486d3c, data_102d1660, Token, data_10485ed0,
                            data_10486d38, data_102d1650);

extern "C" bool fn_035009e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
