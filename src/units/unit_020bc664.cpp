#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020bc24c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020bc2a0(void* p) { return true; }

extern "C" unsigned char data_10015e28[];

extern "C" unsigned char data_10015e1c[];

extern "C" unsigned char data_10015e24[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_020bc5d0(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10015e1c;
            key.string = (const char*)data_10015e28;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10015e24;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_020bc88c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020bc898(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020bc8a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020bc8b0(void* p) { return false; }

extern "C" bool fn_020bc8b8(void* p) { return false; }

extern "C" bool fn_020bc8c0(void* p) { return true; }

extern "C" bool fn_020bc8c8(void* p) { return false; }

extern "C" bool fn_020bc8d0(void* p) { return false; }

extern "C" bool fn_020bc8d8(void* p) { return true; }

extern "C" void* fn_020bc8e4(void*, void*) { return 0; }

extern "C" int fn_020bc8ec(const void*) { return 0; }

extern "C" bool fn_020bc8f4(void* p) { return true; }

extern "C" void* fn_020bc8fc(const void*) { return 0; }

extern "C" bool fn_020bc904(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020bc918(void*) {}

extern "C" void* fn_020bc91c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020bc924(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487308, data_10487304, data_10015dfc, Token,
                            data_10485ed4, data_10486d3c, data_10015dec, Token, data_10485ed0,
                            data_10486d38, data_10015ddc);

extern "C" bool fn_020bc92c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
