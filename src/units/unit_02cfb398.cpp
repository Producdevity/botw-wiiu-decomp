#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cfa464(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cfa4b8(const unsigned char*) { return false; }

extern "C" unsigned char data_101ddab0[];

extern "C" unsigned char data_101ddabc[];

extern "C" unsigned char data_101ddac8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02cfb304(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101ddabc;
            key.string = (const char*)data_101ddab0;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ddac8;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_02cfb5e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cfb5ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cfb5f8(void* p) { return false; }

extern "C" bool fn_02cfb600(void* p) { return false; }

extern "C" bool fn_02cfb608(void* p) { return true; }

extern "C" bool fn_02cfb610(void* p) { return true; }

extern "C" bool fn_02cfb618(void* p) { return false; }

extern "C" bool fn_02cfb620(void* p) { return false; }

extern "C" bool fn_02cfb628(void* p) { return true; }

extern "C" void* fn_02cfb634(void*, void*) { return 0; }

extern "C" int fn_02cfb63c(const void*) { return 0; }

extern "C" bool fn_02cfb644(void* p) { return true; }

extern "C" void* fn_02cfb64c(const void*) { return 0; }

extern "C" bool fn_02cfb654(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cfb668(void*) {}

extern "C" void* fn_02cfb66c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cfb674(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900d4, data_10491178, data_101dda2c, Pointer,
                            data_1048999c, data_104899a0, data_101dda1c, Pointer, data_10487130,
                            data_10487158, data_101dd9dc, Token, data_10485ed4, data_10486d3c,
                            data_101dd9cc, Token, data_10485ed0, data_10486d38, data_101dd9bc);

extern "C" bool fn_02cfb68c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
