#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c639c0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c63a14(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101c8af4[];

extern "C" void* fn_02c63a1c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101c8af4;
    return storage;
}

extern "C" bool fn_02c640d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c640dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c640e8(void*) { return false; }

extern "C" bool fn_02c640f0(void*) { return false; }

extern "C" bool fn_02c640f8(void* p) { return true; }

extern "C" bool fn_02c64100(void*, void*) { return true; }

extern "C" bool fn_02c6410c(void* p) { return false; }

extern "C" bool fn_02c64114(void* p) { return false; }

extern "C" bool fn_02c6411c(void*) { return true; }

extern "C" void fn_02c64124(void*) {}

extern "C" void* fn_02c64128(void*, void*) { return 0; }

extern "C" int fn_02c64130(const void*) { return 0; }

extern "C" bool fn_02c64138(void*, void*, void*) { return true; }

extern "C" void* fn_02c64140(const void*) { return 0; }

extern "C" bool fn_02c64148(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6415c(void*) {}

extern "C" void* fn_02c64160(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c64168(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe58, data_10490ecc, data_101c8ab8, Pointer,
                            data_1048999c, data_104899a0, data_101c8aa8, Pointer, data_10487130,
                            data_10487158, data_101c8a98, Token, data_10485ed4, data_10486d3c,
                            data_101c8a88, Token, data_10485ed0, data_10486d38, data_101c8a78);

extern "C" bool fn_02c64170(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
