#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd9354(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cd93a8(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d90fc[];

extern "C" void* fn_02cd93b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d90fc;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101d90d0[];

extern "C" unsigned char data_101d90dc[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02cda768(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d90d0;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d90dc;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02cdaa04(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cdaa10(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cdaa1c(void*) { return false; }

extern "C" bool fn_02cdaa24(void*) { return false; }

extern "C" bool fn_02cdaa2c(void* p) { return true; }

extern "C" bool fn_02cdaa34(void*, void*) { return true; }

extern "C" bool fn_02cdaa3c(void* p) { return false; }

extern "C" bool fn_02cdaa44(void* p) { return false; }

extern "C" bool fn_02cdaa4c(void*) { return true; }

extern "C" void fn_02cdaa54(void*) {}

extern "C" void* fn_02cdaa58(void*, void*) { return 0; }

extern "C" int fn_02cdaa60(const void*) { return 0; }

extern "C" bool fn_02cdaa68(void*, void*, void*) { return true; }

extern "C" void* fn_02cdaa70(const void*) { return 0; }

extern "C" bool fn_02cdaa78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cdaa8c(void*) {}

extern "C" void* fn_02cdaa90(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cdaa98(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490038, data_104910d4, data_101d9008, Pointer,
                            data_1048999c, data_104899a0, data_101d8ff8, Pointer, data_10487130,
                            data_10487158, data_101d8fe8, Token, data_10485ed4, data_10486d3c,
                            data_101d8fd8, Token, data_10485ed0, data_10486d38, data_101d8fc8);

extern "C" bool fn_02cdaaa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
