#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a94fc[];

extern "C" void* fn_023f9a84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100a94fc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f9ae8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023f9b50(void*, void*) { return true; }

extern "C" unsigned data_104c4afc;

extern "C" float data_104c4b00;

extern "C" float data_104c4b04;

extern "C" unsigned data_104c4b08;

extern "C" const float data_100a94f4;

extern "C" const float data_100a94f8;

extern "C" void fn_023f9b94() {
    data_104c4afc = 0;
    data_104c4b00 = data_100a94f4;
    data_104c4b04 = data_100a94f8;
    data_104c4b08 = 0x8004efu;
}

extern "C" bool fn_023f9bd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f9be0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f9bec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f9bf8(void*) { return false; }

extern "C" bool fn_023f9c00(void*) { return false; }

extern "C" bool fn_023f9c08(void* p) { return true; }

extern "C" void fn_023f9c10(void*) {}

extern "C" bool fn_023f9c14(void* p) { return false; }

extern "C" bool fn_023f9c1c(void* p) { return false; }

extern "C" bool fn_023f9c24(void*) { return true; }

extern "C" void fn_023f9c2c(void*) {}

extern "C" void* fn_023f9c30(void*, void*) { return 0; }

extern "C" int fn_023f9c38(const void*) { return 0; }

extern "C" bool fn_023f9c40(void*, void*, void*) { return true; }

extern "C" void* fn_023f9c48(const void*) { return 0; }

extern "C" bool fn_023f9c50(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f9c64(void*) {}

extern "C" void* fn_023f9c68(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f9c70(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a970, data_1048a974, data_100a94e4, Token,
                            data_10485ed4, data_10486d3c, data_100a94d4, Token, data_10485ed0,
                            data_10486d38, data_100a94c4);

extern "C" bool fn_023f9c78(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
