#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101ce950[];

extern "C" const float data_101ce8c8;

extern "C" void* fn_02c8b7c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101ce950;
    *(float*)((char*)storage + 20) = data_101ce8c8;
    return storage;
}

extern "C" bool fn_02c8c9ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c8c9f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c8ca04(void* p) { return false; }

extern "C" bool fn_02c8ca0c(void* p) { return false; }

extern "C" bool fn_02c8ca14(void* p) { return true; }

extern "C" bool fn_02c8ca1c(void* p) { return true; }

extern "C" bool fn_02c8ca28(void* p) { return false; }

extern "C" bool fn_02c8ca30(void* p) { return false; }

extern "C" bool fn_02c8ca38(void* p) { return true; }

extern "C" void* fn_02c8ca44(void*, void*) { return 0; }

extern "C" int fn_02c8ca4c(const void*) { return 0; }

extern "C" bool fn_02c8ca54(void* p) { return true; }

extern "C" void* fn_02c8ca5c(const void*) { return 0; }

extern "C" bool fn_02c8ca64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c8ca78(void*) {}

extern "C" void* fn_02c8ca7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c8ca84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff00, data_10490fa0, data_101ce6cc, Pointer,
                            data_1048999c, data_104899a0, data_101ce6bc, Pointer, data_10487130,
                            data_10487158, data_101ce6ac, Token, data_10485ed4, data_10486d3c,
                            data_101ce69c, Token, data_10485ed0, data_10486d38, data_101ce68c);

extern "C" bool fn_02c8ca8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
