#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101c90dc[];

extern "C" void* fn_02c655c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101c90dc;
    return storage;
}

extern "C" bool fn_02c65b80(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c65b8c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c65b98(void*) { return false; }

extern "C" bool fn_02c65ba0(void*) { return false; }

extern "C" bool fn_02c65ba8(void* p) { return true; }

extern "C" bool fn_02c65bb0(void*, void*) { return true; }

extern "C" bool fn_02c65bbc(void* p) { return false; }

extern "C" bool fn_02c65bc4(void* p) { return false; }

extern "C" bool fn_02c65bcc(void*) { return true; }

extern "C" void fn_02c65bd4(void*) {}

extern "C" void* fn_02c65bd8(void*, void*) { return 0; }

extern "C" int fn_02c65be0(const void*) { return 0; }

extern "C" bool fn_02c65be8(void*, void*, void*) { return true; }

extern "C" void* fn_02c65bf0(const void*) { return 0; }

extern "C" bool fn_02c65bf8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c65c0c(void*) {}

extern "C" void* fn_02c65c10(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c65c18(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe64, data_10490ed8, data_101c90a8, Pointer,
                            data_1048999c, data_104899a0, data_101c9098, Pointer, data_10487130,
                            data_10487158, data_101c9088, Token, data_10485ed4, data_10486d3c,
                            data_101c9078, Token, data_10485ed0, data_10486d38, data_101c9068);

extern "C" bool fn_02c65c20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c65d60(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c65db4(const unsigned char*) { return true; }

extern "C" void fn_02c65dbc(void*) {}
