#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd6398(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cd63ec(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d8b3c[];

extern "C" void* fn_02cd63f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d8b3c;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101d8b0c[];

extern "C" unsigned char data_101d8b20[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02cd7180(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8b0c;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d8b20;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02cd741c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd7428(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd7434(void*) { return false; }

extern "C" bool fn_02cd743c(void*) { return false; }

extern "C" bool fn_02cd7444(void* p) { return true; }

extern "C" bool fn_02cd744c(void*, void*) { return true; }

extern "C" bool fn_02cd7454(void* p) { return false; }

extern "C" bool fn_02cd745c(void* p) { return false; }

extern "C" bool fn_02cd7464(void*) { return true; }

extern "C" void fn_02cd746c(void*) {}

extern "C" void* fn_02cd7470(void*, void*) { return 0; }

extern "C" int fn_02cd7478(const void*) { return 0; }

extern "C" bool fn_02cd7480(void*, void*, void*) { return true; }

extern "C" void* fn_02cd7488(const void*) { return 0; }

extern "C" bool fn_02cd7490(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd74a4(void*) {}

extern "C" void* fn_02cd74a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd74b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049002c, data_104910c8, data_101d8ad4, Pointer,
                            data_1048999c, data_104899a0, data_101d8ac4, Pointer, data_10487130,
                            data_10487158, data_101d8a84, Token, data_10485ed4, data_10486d3c,
                            data_101d8a74, Token, data_10485ed0, data_10486d38, data_101d8a64);

extern "C" bool fn_02cd74b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
