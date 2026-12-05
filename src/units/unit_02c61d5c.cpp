#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c61550(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c615a4(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101c86f0[];

extern "C" void* fn_02c615b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101c86f0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101c86d4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02c61d1c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101c86d4;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c61f84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c61f90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c61f9c(void*) { return false; }

extern "C" bool fn_02c61fa4(void*) { return false; }

extern "C" bool fn_02c61fac(void* p) { return true; }

extern "C" bool fn_02c61fb4(void*, void*) { return true; }

extern "C" bool fn_02c61fbc(void* p) { return false; }

extern "C" bool fn_02c61fc4(void* p) { return false; }

extern "C" bool fn_02c61fcc(void*) { return true; }

extern "C" void fn_02c61fd4(void*) {}

extern "C" void* fn_02c61fd8(void*, void*) { return 0; }

extern "C" int fn_02c61fe0(const void*) { return 0; }

extern "C" bool fn_02c61fe8(void*, void*, void*) { return true; }

extern "C" void* fn_02c61ff0(const void*) { return 0; }

extern "C" bool fn_02c61ff8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c6200c(void*) {}

extern "C" void* fn_02c62010(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c62018(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe50, data_10490ec4, data_101c869c, Pointer,
                            data_1048999c, data_104899a0, data_101c868c, Pointer, data_10487130,
                            data_10487158, data_101c867c, Token, data_10485ed4, data_10486d3c,
                            data_101c866c, Token, data_10485ed0, data_10486d38, data_101c865c);

extern "C" bool fn_02c62020(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
