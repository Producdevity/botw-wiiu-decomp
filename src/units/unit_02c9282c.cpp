#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c920a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c920f4(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cf7c0[];

extern "C" void* fn_02c920fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cf7c0;
    return storage;
}

extern "C" void fn_02c92818(void* object) {
    char* value = *(char**)object;
    *(int*)(value + 2120) = (*(int*)(value + 2120)) & 0xffffbfff;
}

extern "C" bool fn_02c92a54(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c92a60(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c92a6c(void*) { return false; }

extern "C" bool fn_02c92a74(void*) { return false; }

extern "C" bool fn_02c92a7c(void* p) { return true; }

extern "C" bool fn_02c92a84(void*, void*) { return true; }

extern "C" bool fn_02c92a90(void* p) { return false; }

extern "C" bool fn_02c92a98(void* p) { return false; }

extern "C" bool fn_02c92aa0(void*) { return true; }

extern "C" void fn_02c92aa8(void*) {}

extern "C" void* fn_02c92aac(void*, void*) { return 0; }

extern "C" int fn_02c92ab4(const void*) { return 0; }

extern "C" bool fn_02c92abc(void*, void*, void*) { return true; }

extern "C" void* fn_02c92ac4(const void*) { return 0; }

extern "C" bool fn_02c92acc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c92ae0(void*) {}

extern "C" void* fn_02c92ae4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c92aec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff1c, data_10490fbc, data_101cf784, Pointer,
                            data_1048999c, data_104899a0, data_101cf774, Pointer, data_10487130,
                            data_10487158, data_101cf754, Token, data_10485ed4, data_10486d3c,
                            data_101cf744, Token, data_10485ed0, data_10486d38, data_101cf734);

extern "C" bool fn_02c92af4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
