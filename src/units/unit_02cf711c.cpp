#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf6b28(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cf6b7c(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dd078[];

extern "C" void* fn_02cf6b84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101dd078;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101dd054[];

extern "C" unsigned char data_101dd060[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02cf70a8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dd054;
        fn_030e9be0(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dd060;
    }
    fn_030e9be0(self, (char*)self + 24, &key);
}

extern "C" bool fn_02cf7344(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cf7350(void*) { return false; }

extern "C" bool fn_02cf7358(void*) { return false; }

extern "C" bool fn_02cf7360(void* p) { return true; }

extern "C" bool fn_02cf7368(void*, void*) { return true; }

extern "C" bool fn_02cf7370(void* p) { return false; }

extern "C" bool fn_02cf7378(void* p) { return false; }

extern "C" bool fn_02cf7380(void*) { return true; }

extern "C" void fn_02cf7388(void*) {}

extern "C" void* fn_02cf738c(void*, void*) { return 0; }

extern "C" int fn_02cf7394(const void*) { return 0; }

extern "C" bool fn_02cf739c(void*, void*, void*) { return true; }

extern "C" void* fn_02cf73a4(const void*) { return 0; }

extern "C" bool fn_02cf73ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf73c0(void*) {}

extern "C" void* fn_02cf73c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf73cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900bc, data_10491160, data_101dd018, Pointer,
                            data_1048999c, data_104899a0, data_101dd008, Pointer, data_10487130,
                            data_10487158, data_101dcff8, Token, data_10485ed4, data_10486d3c,
                            data_101dcfe8, Token, data_10485ed0, data_10486d38, data_101dcfd8);

extern "C" bool fn_02cf73d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
