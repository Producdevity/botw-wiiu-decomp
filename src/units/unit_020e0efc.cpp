#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023af7a0(void*, const void*);

extern "C" unsigned char data_1001c750[];

extern "C" void* fn_020e0c70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(116);
        if (!storage)
            return storage;
    }
    fn_023af7a0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1001c750;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020e0cd4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_020e0d30(void* p) { return true; }

extern "C" bool fn_020e0f50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020e0f5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020e0f68(void* p) { return false; }

extern "C" bool fn_020e0f70(void* p) { return false; }

extern "C" bool fn_020e0f78(void* p) { return true; }

extern "C" bool fn_020e0f80(void* p) { return false; }

extern "C" bool fn_020e0f88(void* p) { return false; }

extern "C" bool fn_020e0f90(void* p) { return true; }

extern "C" void* fn_020e0f9c(void*, void*) { return 0; }

extern "C" int fn_020e0fa4(const void*) { return 0; }

extern "C" bool fn_020e0fac(void* p) { return true; }

extern "C" void* fn_020e0fb4(const void*) { return 0; }

extern "C" bool fn_020e0fbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020e0fd0(void*) {}

extern "C" void* fn_020e0fd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020e0fdc(void*, const void*) { return true; }

extern "C" bool fn_020e0fe4(const unsigned char*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104872bc, data_104872c0, data_1001c730, Pointer,
                            data_104872b4, data_104872b8, data_1001c720, Pointer, data_10487130,
                            data_10487158, data_1001c710, Token, data_10485ed4, data_10486d3c,
                            data_1001c700, Token, data_10485ed0, data_10486d38, data_1001c6f0);

extern "C" bool fn_020e0fec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
