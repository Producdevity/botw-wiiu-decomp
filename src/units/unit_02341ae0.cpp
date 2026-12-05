#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023409f8(void*, const void*);

extern "C" unsigned char data_10089c90[];

extern "C" void* fn_023419d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_023409f8(storage, arg);
    *(const void**)((char*)storage + 12) = data_10089c90;
    return storage;
}

extern "C" void fn_02340abc(void* object, unsigned flags);

extern "C" void fn_02341a3c(void* object, unsigned flags) {
    teardown::destroy<fn_02340abc, 0, 0>(object, flags);
}

extern "C" unsigned data_104b9b5c;

extern "C" float data_104b9b60;

extern "C" float data_104b9b64;

extern "C" unsigned data_104b9b68;

extern "C" const float data_10089c88;

extern "C" const float data_10089c8c;

extern "C" void fn_02341ae0() {
    data_104b9b5c = 0;
    data_104b9b60 = data_10089c88;
    data_104b9b64 = data_10089c8c;
    data_104b9b68 = 0x8004efu;
}

extern "C" bool fn_02341b20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02341b2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02341b38(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02341b44(void*) { return false; }

extern "C" bool fn_02341b4c(void*) { return false; }

extern "C" bool fn_02341b54(void* p) { return true; }

extern "C" bool fn_02341b5c(void* p) { return false; }

extern "C" bool fn_02341b64(void* p) { return false; }

extern "C" bool fn_02341b6c(void*) { return true; }

extern "C" void fn_02341b74(void*) {}

extern "C" void* fn_02341b78(void*, void*) { return 0; }

extern "C" int fn_02341b80(const void*) { return 0; }

extern "C" bool fn_02341b88(void*, void*, void*) { return true; }

extern "C" void* fn_02341b90(const void*) { return 0; }

extern "C" bool fn_02341b98(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02341bac(void*) {}

extern "C" void* fn_02341bb0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02341bb8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489f54, data_10489f58, data_10089c78, Pointer,
                            data_10489f3c, data_10489f40, data_10089c68, Pointer, data_10487130,
                            data_10487158, data_10089c58, Token, data_10485ed4, data_10486d3c,
                            data_10089c48, Token, data_10485ed0, data_10486d38, data_10089c38);

extern "C" bool fn_02341bc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
