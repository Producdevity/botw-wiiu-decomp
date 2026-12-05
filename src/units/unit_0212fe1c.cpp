#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0212f544(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0212f598(void* p) { return true; }

extern "C" unsigned char data_100287c8[];

extern "C" unsigned char data_100287d4[];

extern "C" unsigned char data_100287c0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0212fd88(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100287d4;
            key.string = (const char*)data_100287c8;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100287c0;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_0212fe90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0212fe9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0212fea8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0212feb4(void* p) { return false; }

extern "C" bool fn_0212febc(void* p) { return false; }

extern "C" bool fn_0212fec4(void* p) { return true; }

extern "C" bool fn_0212fecc(void* p) { return false; }

extern "C" bool fn_0212fed4(void* p) { return false; }

extern "C" bool fn_0212fedc(void* p) { return true; }

extern "C" void* fn_0212fee8(void*, void*) { return 0; }

extern "C" int fn_0212fef0(const void*) { return 0; }

extern "C" bool fn_0212fef8(void* p) { return true; }

extern "C" void* fn_0212ff00(const void*) { return 0; }

extern "C" bool fn_0212ff08(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0212ff1c(void*) {}

extern "C" void* fn_0212ff20(const void*, unsigned int) { return 0; }

extern "C" bool fn_0212ff28(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487af4, data_10487af0, data_10028770, Token,
                            data_10485ed4, data_10486d3c, data_10028760, Token, data_10485ed0,
                            data_10486d38, data_10028750);

extern "C" bool fn_0212ff30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
