#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d4264[];

extern "C" void* fn_02caffb4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d4264;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void* data_10467be0;

extern "C" bool fn_02e2a01c(void* object);

extern "C" bool fn_02cb0020() {
    void* object = data_10467be0;
    if (object) {
        if (fn_02e2a01c(object))
            return true;
    }
    return false;
}

extern "C" unsigned char data_101d4250[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02cb1334(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d4250;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" int fn_02cb159c(void* object) { return (*(unsigned char*)((char*)object + 11)) & 1; }

extern "C" bool fn_02cb15a8(void*) { return false; }

extern "C" bool fn_02cb15b0(void*) { return false; }

extern "C" bool fn_02cb15b8(void* p) { return true; }

extern "C" bool fn_02cb15c0(void*, void*) { return true; }

extern "C" bool fn_02cb15c8(void* p) { return false; }

extern "C" bool fn_02cb15d0(void* p) { return false; }

extern "C" bool fn_02cb15d8(void*) { return true; }

extern "C" void fn_02cb15e0(void*) {}

extern "C" void* fn_02cb15e4(void*, void*) { return 0; }

extern "C" int fn_02cb15ec(const void*) { return 0; }

extern "C" bool fn_02cb15f4(void*, void*, void*) { return true; }

extern "C" void* fn_02cb15fc(const void*) { return 0; }

extern "C" bool fn_02cb1604(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cb1618(void*) {}

extern "C" void* fn_02cb161c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cb1624(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffb0, data_10491050, data_101d41b8, Pointer,
                            data_1048999c, data_104899a0, data_101d41a8, Pointer, data_10487130,
                            data_10487158, data_101d4198, Token, data_10485ed4, data_10486d3c,
                            data_101d4188, Token, data_10485ed0, data_10486d38, data_101d4178);

extern "C" bool fn_02cb162c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
