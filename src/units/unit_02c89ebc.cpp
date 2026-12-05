#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c89480(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c894d4(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101ce214[];

extern "C" void* fn_02c894e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101ce214;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101ce1f0[];

extern "C" unsigned char data_101ce1fc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02c89e48(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ce1f0;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ce1fc;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02c8a868(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c8a874(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c8a880(void*) { return false; }

extern "C" bool fn_02c8a888(void*) { return false; }

extern "C" bool fn_02c8a890(void* p) { return true; }

extern "C" bool fn_02c8a898(void*, void*) { return true; }

extern "C" bool fn_02c8a8a0(void* p) { return false; }

extern "C" bool fn_02c8a8a8(void* p) { return false; }

extern "C" bool fn_02c8a8b0(void*) { return true; }

extern "C" void fn_02c8a8b8(void*) {}

extern "C" void* fn_02c8a8bc(void*, void*) { return 0; }

extern "C" int fn_02c8a8c4(const void*) { return 0; }

extern "C" bool fn_02c8a8cc(void*, void*, void*) { return true; }

extern "C" void* fn_02c8a8d4(const void*) { return 0; }

extern "C" bool fn_02c8a8dc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c8a8f0(void*) {}

extern "C" void* fn_02c8a8f4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c8a8fc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fef0, data_10490f94, data_101cdf94, Pointer,
                            data_1048999c, data_104899a0, data_101cdf84, Pointer, data_10487130,
                            data_10487158, data_101cdf44, Token, data_10485ed4, data_10486d3c,
                            data_101cdf34, Token, data_10485ed0, data_10486d38, data_101cdf24);

extern "C" bool fn_02c8a914(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
