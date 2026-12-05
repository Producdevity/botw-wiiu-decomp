#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101c854c[];

extern "C" void* fn_02c60948(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101c854c;
    return storage;
}

extern "C" bool fn_02c61374(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c61380(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c6138c(void*) { return false; }

extern "C" bool fn_02c61394(void*) { return false; }

extern "C" bool fn_02c6139c(void* p) { return true; }

extern "C" bool fn_02c613a4(void*, void*) { return true; }

extern "C" bool fn_02c613ac(void* p) { return false; }

extern "C" bool fn_02c613b4(void* p) { return false; }

extern "C" bool fn_02c613bc(void*) { return true; }

extern "C" void fn_02c613c4(void*) {}

extern "C" void* fn_02c613c8(void*, void*) { return 0; }

extern "C" int fn_02c613d0(const void*) { return 0; }

extern "C" bool fn_02c613d8(void*, void*, void*) { return true; }

extern "C" void* fn_02c613e0(const void*) { return 0; }

extern "C" bool fn_02c613e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c613fc(void*) {}

extern "C" void* fn_02c61400(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c61408(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe4c, data_10490ec0, data_101c84ec, Pointer,
                            data_1048999c, data_104899a0, data_101c84dc, Pointer, data_10487130,
                            data_10487158, data_101c84cc, Token, data_10485ed4, data_10486d3c,
                            data_101c84bc, Token, data_10485ed0, data_10486d38, data_101c84ac);

extern "C" bool fn_02c61410(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
