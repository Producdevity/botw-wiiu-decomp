#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c648ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101c8dec[];

extern "C" void* fn_02c64948(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101c8dec;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_02c64c2c(void* object) {
    char* value = *(char**)object;
    *(int*)(value + 2108) = (*(int*)(value + 2108)) & 0xfffff7ff;
}

extern "C" unsigned char data_101c8dd4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02c64c40(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101c8dd4;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c64ea8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c64eb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c64ec0(void*) { return false; }

extern "C" bool fn_02c64ec8(void*) { return false; }

extern "C" bool fn_02c64ed0(void* p) { return true; }

extern "C" bool fn_02c64ed8(void*, void*) { return true; }

extern "C" bool fn_02c64ee0(void* p) { return false; }

extern "C" bool fn_02c64ee8(void* p) { return false; }

extern "C" bool fn_02c64ef0(void*) { return true; }

extern "C" void fn_02c64ef8(void*) {}

extern "C" void* fn_02c64efc(void*, void*) { return 0; }

extern "C" int fn_02c64f04(const void*) { return 0; }

extern "C" bool fn_02c64f0c(void*, void*, void*) { return true; }

extern "C" void* fn_02c64f14(const void*) { return 0; }

extern "C" bool fn_02c64f1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c64f30(void*) {}

extern "C" void* fn_02c64f34(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c64f3c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe5c, data_10490ed0, data_101c8da0, Pointer,
                            data_1048999c, data_104899a0, data_101c8d90, Pointer, data_10487130,
                            data_10487158, data_101c8d80, Token, data_10485ed4, data_10486d3c,
                            data_101c8d70, Token, data_10485ed0, data_10486d38, data_101c8d60);

extern "C" bool fn_02c64f44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
