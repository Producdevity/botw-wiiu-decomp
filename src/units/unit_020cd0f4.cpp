#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020ccd2c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020ccd80(void* p) { return true; }

extern "C" void fn_03c6fe08(int, int, int);

extern "C" void fn_020cce14(void* object, int value) {
    fn_03c6fe08((*(int*)object) + 504, (int)((char*)object + 36), value);
}

extern "C" unsigned char data_10018ba0[];

extern "C" unsigned char data_10018bb0[];

extern "C" unsigned char data_10018b98[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_020cd060(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10018bb0;
            key.string = (const char*)data_10018ba0;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10018b98;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_020cd148(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020cd154(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020cd160(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020cd16c(void* p) { return false; }

extern "C" bool fn_020cd174(void* p) { return false; }

extern "C" bool fn_020cd17c(void* p) { return true; }

extern "C" bool fn_020cd184(void* p) { return false; }

extern "C" bool fn_020cd18c(void* p) { return false; }

extern "C" bool fn_020cd194(void* p) { return true; }

extern "C" void* fn_020cd1a0(void*, void*) { return 0; }

extern "C" int fn_020cd1a8(const void*) { return 0; }

extern "C" bool fn_020cd1b0(void* p) { return true; }

extern "C" void* fn_020cd1b8(const void*) { return 0; }

extern "C" bool fn_020cd1c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020cd1d4(void*) {}

extern "C" void* fn_020cd1d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020cd1e0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487508, data_1048750c, data_10018b7c, Token,
                            data_10485ed4, data_10486d3c, data_10018b6c, Token, data_10485ed0,
                            data_10486d38, data_10018b5c);

extern "C" bool fn_020cd1e8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
