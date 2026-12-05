#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca5d98(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ca5dec(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d28f8[];

extern "C" void* fn_02ca5df4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d28f8;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101d28dc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02ca65e0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d28dc;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02ca6848(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02ca6854(void*) { return false; }

extern "C" bool fn_02ca685c(void*) { return false; }

extern "C" bool fn_02ca6864(void* p) { return true; }

extern "C" bool fn_02ca686c(void*, void*) { return true; }

extern "C" bool fn_02ca6874(void* p) { return false; }

extern "C" bool fn_02ca687c(void* p) { return false; }

extern "C" bool fn_02ca6884(void*) { return true; }

extern "C" void fn_02ca688c(void*) {}

extern "C" void* fn_02ca6890(void*, void*) { return 0; }

extern "C" int fn_02ca6898(const void*) { return 0; }

extern "C" bool fn_02ca68a0(void*, void*, void*) { return true; }

extern "C" void* fn_02ca68a8(const void*) { return 0; }

extern "C" bool fn_02ca68b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca68c4(void*) {}

extern "C" void* fn_02ca68c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca68d0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff88, data_10491028, data_101d2870, Pointer,
                            data_1048999c, data_104899a0, data_101d2860, Pointer, data_10487130,
                            data_10487158, data_101d2850, Token, data_10485ed4, data_10486d3c,
                            data_101d2840, Token, data_10485ed0, data_10486d38, data_101d2830);

extern "C" bool fn_02ca68d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
