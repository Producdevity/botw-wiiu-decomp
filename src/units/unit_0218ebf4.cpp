#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_032676b0(void*, const void*);

extern "C" unsigned char data_1003aa3c[];

extern "C" void* fn_0218e64c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_032676b0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003aa3c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0218e6b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0218ee1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0218ee28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218ee34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0218ee40(void*) { return false; }

extern "C" bool fn_0218ee48(void*) { return false; }

extern "C" bool fn_0218ee50(void* p) { return true; }

extern "C" bool fn_0218ee58(void*, void*) { return true; }

extern "C" bool fn_0218ee60(void* p) { return false; }

extern "C" bool fn_0218ee68(void* p) { return false; }

extern "C" bool fn_0218ee70(void*) { return true; }

extern "C" void fn_0218ee78(void*) {}

extern "C" void* fn_0218ee7c(void*, void*) { return 0; }

extern "C" int fn_0218ee84(const void*) { return 0; }

extern "C" bool fn_0218ee8c(void*, void*, void*) { return true; }

extern "C" void* fn_0218ee94(const void*) { return 0; }

extern "C" bool fn_0218ee9c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0218eeb0(void*) {}

extern "C" void* fn_0218eeb4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218eebc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488224, data_10488228, data_1003a9f8, Pointer,
                            data_10486efc, data_10486f00, data_1003a9e8, Pointer, data_10485ed4,
                            data_10486d3c, data_1003a9c8, Pointer, data_10485ed0, data_10486d38,
                            data_1003a9b8);

extern "C" bool fn_0218eec4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
