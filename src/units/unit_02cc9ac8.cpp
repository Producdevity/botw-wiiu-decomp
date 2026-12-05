#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_101d6df8[];

extern "C" unsigned char data_101d6de8[];

extern "C" unsigned char data_101d6e08[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02cc9a34(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101d6de8;
            key.string = (const char*)data_101d6df8;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d6e08;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_02cc9cf0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cc9cfc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cc9d08(void* p) { return false; }

extern "C" bool fn_02cc9d10(void* p) { return false; }

extern "C" bool fn_02cc9d18(void* p) { return true; }

extern "C" bool fn_02cc9d20(void* p) { return true; }

extern "C" bool fn_02cc9d28(void* p) { return false; }

extern "C" bool fn_02cc9d30(void* p) { return false; }

extern "C" bool fn_02cc9d38(void* p) { return true; }

extern "C" void* fn_02cc9d44(void*, void*) { return 0; }

extern "C" int fn_02cc9d4c(const void*) { return 0; }

extern "C" bool fn_02cc9d54(void* p) { return true; }

extern "C" void* fn_02cc9d5c(const void*) { return 0; }

extern "C" bool fn_02cc9d64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cc9d78(void*) {}

extern "C" void* fn_02cc9d7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cc9d84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffec, data_1049108c, data_101d6d60, Pointer,
                            data_1048999c, data_104899a0, data_101d6d50, Pointer, data_10487130,
                            data_10487158, data_101d6d30, Token, data_10485ed4, data_10486d3c,
                            data_101d6d20, Token, data_10485ed0, data_10486d38, data_101d6d10);

extern "C" bool fn_02cc9d8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
