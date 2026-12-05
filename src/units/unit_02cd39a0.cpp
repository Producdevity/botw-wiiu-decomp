#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd36dc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cd3730(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d824c[];

extern "C" void* fn_02cd3738(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d824c;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101d821c[];

extern "C" unsigned char data_101d822c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02cd392c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d821c;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d822c;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02cd3bc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd3bd4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd3be0(void*) { return false; }

extern "C" bool fn_02cd3be8(void*) { return false; }

extern "C" bool fn_02cd3bf0(void* p) { return true; }

extern "C" bool fn_02cd3bf8(void*, void*) { return true; }

extern "C" bool fn_02cd3c00(void* p) { return false; }

extern "C" bool fn_02cd3c08(void* p) { return false; }

extern "C" bool fn_02cd3c10(void*) { return true; }

extern "C" void fn_02cd3c18(void*) {}

extern "C" void* fn_02cd3c1c(void*, void*) { return 0; }

extern "C" int fn_02cd3c24(const void*) { return 0; }

extern "C" bool fn_02cd3c2c(void*, void*, void*) { return true; }

extern "C" void* fn_02cd3c34(const void*) { return 0; }

extern "C" bool fn_02cd3c3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd3c50(void*) {}

extern "C" void* fn_02cd3c54(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd3c5c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490014, data_104910b4, data_101d8204, Pointer,
                            data_1048999c, data_104899a0, data_101d81f4, Pointer, data_10487130,
                            data_10487158, data_101d81e4, Token, data_10485ed4, data_10486d3c,
                            data_101d81d4, Token, data_10485ed0, data_10486d38, data_101d81c4);

extern "C" bool fn_02cd3c64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
