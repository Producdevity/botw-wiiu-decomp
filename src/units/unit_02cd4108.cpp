#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd3da4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cd3df8(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d83dc[];

extern "C" void* fn_02cd3e00(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d83dc;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101d83c0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02cd40c8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d83c0;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02cd4330(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd433c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd4348(void*) { return false; }

extern "C" bool fn_02cd4350(void*) { return false; }

extern "C" bool fn_02cd4358(void* p) { return true; }

extern "C" bool fn_02cd4360(void*, void*) { return true; }

extern "C" bool fn_02cd4368(void* p) { return false; }

extern "C" bool fn_02cd4370(void* p) { return false; }

extern "C" bool fn_02cd4378(void*) { return true; }

extern "C" void fn_02cd4380(void*) {}

extern "C" void* fn_02cd4384(void*, void*) { return 0; }

extern "C" int fn_02cd438c(const void*) { return 0; }

extern "C" bool fn_02cd4394(void*, void*, void*) { return true; }

extern "C" void* fn_02cd439c(const void*) { return 0; }

extern "C" bool fn_02cd43a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd43b8(void*) {}

extern "C" void* fn_02cd43bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd43c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490018, data_104910b8, data_101d8394, Pointer,
                            data_1048999c, data_104899a0, data_101d8384, Pointer, data_10487130,
                            data_10487158, data_101d8374, Token, data_10485ed4, data_10486d3c,
                            data_101d8364, Token, data_10485ed0, data_10486d38, data_101d8354);

extern "C" bool fn_02cd43cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
