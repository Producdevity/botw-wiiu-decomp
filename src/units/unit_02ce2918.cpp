#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce23cc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02ce2420(void* p) { return *((unsigned char*)p + 16); }

extern "C" unsigned char data_101da648[];

extern "C" unsigned char data_101da654[];

extern "C" unsigned char data_101da660[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02ce2884(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101da654;
            key.string = (const char*)data_101da648;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101da660;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_02ce2b40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce2b4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce2b58(void* p) { return false; }

extern "C" bool fn_02ce2b60(void* p) { return false; }

extern "C" bool fn_02ce2b68(void* p) { return true; }

extern "C" bool fn_02ce2b70(void* p) { return true; }

extern "C" bool fn_02ce2b78(void* p) { return false; }

extern "C" bool fn_02ce2b80(void* p) { return false; }

extern "C" bool fn_02ce2b88(void* p) { return true; }

extern "C" void* fn_02ce2b94(void*, void*) { return 0; }

extern "C" int fn_02ce2b9c(const void*) { return 0; }

extern "C" bool fn_02ce2ba4(void* p) { return true; }

extern "C" void* fn_02ce2bac(const void*) { return 0; }

extern "C" bool fn_02ce2bb4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce2bc8(void*) {}

extern "C" void* fn_02ce2bcc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce2bd4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049006c, data_10491108, data_101da5f8, Pointer,
                            data_1048999c, data_104899a0, data_101da5e8, Pointer, data_10487130,
                            data_10487158, data_101da5d8, Token, data_10485ed4, data_10486d3c,
                            data_101da5c8, Token, data_10485ed0, data_10486d38, data_101da5b8);

extern "C" bool fn_02ce2bdc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
