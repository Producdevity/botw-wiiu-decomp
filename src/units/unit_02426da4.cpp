#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_024252d4(void*, const void*);

extern "C" unsigned char data_100b19bc[];

extern "C" void* fn_02426c64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_024252d4(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b19bc;
    return storage;
}

extern "C" bool fn_02426d58(void*, void*) { return true; }

extern "C" bool fn_02426df8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02426e04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02426e10(void*) { return false; }

extern "C" bool fn_02426e18(void*) { return false; }

extern "C" bool fn_02426e20(void* p) { return true; }

extern "C" bool fn_02426e28(void* p) { return false; }

extern "C" bool fn_02426e30(void* p) { return false; }

extern "C" bool fn_02426e38(void*) { return true; }

extern "C" void fn_02426e40(void*) {}

extern "C" void* fn_02426e44(void*, void*) { return 0; }

extern "C" int fn_02426e4c(const void*) { return 0; }

extern "C" bool fn_02426e54(void*, void*, void*) { return true; }

extern "C" void* fn_02426e5c(const void*) { return 0; }

extern "C" bool fn_02426e64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02426e78(void*) {}

extern "C" void* fn_02426e7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02426e84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ac54, data_1048ac58, data_100b19a4, Pointer,
                            data_1048729c, data_104872a0, data_100b1994, Pointer, data_10487130,
                            data_10487158, data_100b195c, Token, data_10485ed4, data_10486d3c,
                            data_100b194c, Token, data_10485ed0, data_10486d38, data_100b193c);

extern "C" bool fn_02426e8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
