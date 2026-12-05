#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c8fda8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c8fdfc(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cf118[];

extern "C" void* fn_02c8fe04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101cf118;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101cf100[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02c9050c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101cf100;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c90774(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c90780(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c9078c(void*) { return false; }

extern "C" bool fn_02c90794(void*) { return false; }

extern "C" bool fn_02c9079c(void* p) { return true; }

extern "C" bool fn_02c907a4(void*, void*) { return true; }

extern "C" bool fn_02c907ac(void* p) { return false; }

extern "C" bool fn_02c907b4(void* p) { return false; }

extern "C" bool fn_02c907bc(void*) { return true; }

extern "C" void fn_02c907c4(void*) {}

extern "C" void* fn_02c907c8(void*, void*) { return 0; }

extern "C" int fn_02c907d0(const void*) { return 0; }

extern "C" bool fn_02c907d8(void*, void*, void*) { return true; }

extern "C" void* fn_02c907e0(const void*) { return 0; }

extern "C" bool fn_02c907e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c907fc(void*) {}

extern "C" void* fn_02c90800(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c90808(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff0c, data_10490fac, data_101cf0b4, Pointer,
                            data_1048999c, data_104899a0, data_101cf0a4, Pointer, data_10487130,
                            data_10487158, data_101cf084, Token, data_10485ed4, data_10486d3c,
                            data_101cf074, Token, data_10485ed0, data_10486d38, data_101cf064);

extern "C" bool fn_02c90810(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
