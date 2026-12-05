#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_03269c7c(void*, const void*);

extern "C" unsigned char data_1005d398[];

extern "C" void* fn_02232b68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_03269c7c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1005d398;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02232bcc(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" unsigned data_104ae638;

extern "C" float data_104ae63c;

extern "C" float data_104ae640;

extern "C" unsigned data_104ae644;

extern "C" const float data_1005d390;

extern "C" const float data_1005d394;

extern "C" void fn_02232d84() {
    data_104ae638 = 0;
    data_104ae63c = data_1005d390;
    data_104ae640 = data_1005d394;
    data_104ae644 = 0x8004efu;
}

extern "C" bool fn_02232dc4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02232dd0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02232ddc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02232de8(void*) { return false; }

extern "C" bool fn_02232df0(void*) { return false; }

extern "C" bool fn_02232df8(void* p) { return true; }

extern "C" bool fn_02232e00(void* p) { return false; }

extern "C" bool fn_02232e08(void* p) { return false; }

extern "C" bool fn_02232e10(void*) { return true; }

extern "C" void fn_02232e18(void*) {}

extern "C" void* fn_02232e1c(void*, void*) { return 0; }

extern "C" int fn_02232e24(const void*) { return 0; }

extern "C" bool fn_02232e2c(void*, void*, void*) { return true; }

extern "C" void* fn_02232e34(const void*) { return 0; }

extern "C" bool fn_02232e3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02232e50(void*) {}

extern "C" void* fn_02232e54(const void*, unsigned int) { return 0; }

extern "C" bool fn_02232e5c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488edc, data_10488ee0, data_1005d36c, Pointer,
                            data_10488ed4, data_10488ed8, data_1005d35c, Pointer, data_10485ed4,
                            data_10486d3c, data_1005d34c, Pointer, data_10485ed0, data_10486d38,
                            data_1005d33c);

extern "C" bool fn_02232e64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
