#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02440b84(const unsigned char*) { return false; }

extern "C" int fn_02440b8c(void* p) { return 16384; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0243f440(void*, const void*);

extern "C" unsigned char data_100b5e70[];

extern "C" void* fn_02440b94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    fn_0243f440(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b5e70;
    return storage;
}

extern "C" unsigned data_104c7518;

extern "C" float data_104c751c;

extern "C" float data_104c7520;

extern "C" unsigned data_104c7524;

extern "C" const float data_100b5e68;

extern "C" const float data_100b5e6c;

extern "C" void fn_02440c88() {
    data_104c7518 = 0;
    data_104c751c = data_100b5e68;
    data_104c7520 = data_100b5e6c;
    data_104c7524 = 0x8004efu;
}

extern "C" bool fn_02440cc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02440cd4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02440ce0(void*) { return false; }

extern "C" bool fn_02440ce8(void*) { return false; }

extern "C" bool fn_02440cf0(void* p) { return true; }

extern "C" bool fn_02440cf8(void*, void*) { return true; }

extern "C" bool fn_02440d00(void* p) { return false; }

extern "C" bool fn_02440d08(void* p) { return false; }

extern "C" bool fn_02440d10(void*) { return true; }

extern "C" void fn_02440d18(void*) {}

extern "C" void* fn_02440d1c(void*, void*) { return 0; }

extern "C" int fn_02440d24(const void*) { return 0; }

extern "C" bool fn_02440d2c(void*, void*, void*) { return true; }

extern "C" void* fn_02440d34(const void*) { return 0; }

extern "C" bool fn_02440d3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02440d50(void*) {}

extern "C" void* fn_02440d54(const void*, unsigned int) { return 0; }

extern "C" bool fn_02440d5c(void*, const void*) { return true; }

extern "C" bool fn_02440d64(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ada4, data_1048ada8, data_100b5e58, Pointer,
                            data_1048ada0, data_1048ad9c, data_100b5e48, Pointer, data_10487130,
                            data_10487158, data_100b5e10, Token, data_10485ed4, data_10486d3c,
                            data_100b5e00, Token, data_10485ed0, data_10486d38, data_100b5df0);

extern "C" bool fn_02440d6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
