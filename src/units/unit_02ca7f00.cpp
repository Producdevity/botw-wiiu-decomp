#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca7920(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02ca7974(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02ca797c(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d2da4[];

extern "C" void* fn_02ca7980(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d2da4;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101d2d90[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02ca7ec0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d2d90;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02ca8128(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ca8134(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ca8140(void*) { return false; }

extern "C" bool fn_02ca8148(void*) { return false; }

extern "C" bool fn_02ca8150(void* p) { return true; }

extern "C" bool fn_02ca8158(void*, void*) { return true; }

extern "C" bool fn_02ca8160(void* p) { return false; }

extern "C" bool fn_02ca8168(void* p) { return false; }

extern "C" bool fn_02ca8170(void*) { return true; }

extern "C" void fn_02ca8178(void*) {}

extern "C" void* fn_02ca817c(void*, void*) { return 0; }

extern "C" int fn_02ca8184(const void*) { return 0; }

extern "C" bool fn_02ca818c(void*, void*, void*) { return true; }

extern "C" void* fn_02ca8194(const void*) { return 0; }

extern "C" bool fn_02ca819c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca81b0(void*) {}

extern "C" void* fn_02ca81b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca81bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff94, data_10491034, data_101d2d54, Pointer,
                            data_1048999c, data_104899a0, data_101d2d44, Pointer, data_10487130,
                            data_10487158, data_101d2d34, Token, data_10485ed4, data_10486d3c,
                            data_101d2d24, Token, data_10485ed0, data_10486d38, data_101d2d14);

extern "C" bool fn_02ca81c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
