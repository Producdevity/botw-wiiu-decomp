#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02082bc0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02082c14(void* p) { return true; }

extern "C" unsigned char data_1000f610[];

extern "C" unsigned char data_1000f5ec[];

extern "C" unsigned char data_1000f604[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02082fe4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1000f5ec;
            key.string = (const char*)data_1000f610;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000f604;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_020830cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020830d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020830e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020830f0(void* p) { return false; }

extern "C" bool fn_020830f8(void* p) { return false; }

extern "C" bool fn_02083100(void* p) { return true; }

extern "C" bool fn_02083108(void* p) { return false; }

extern "C" bool fn_02083110(void* p) { return false; }

extern "C" bool fn_02083118(void* p) { return true; }

extern "C" void* fn_02083124(void*, void*) { return 0; }

extern "C" int fn_0208312c(const void*) { return 0; }

extern "C" bool fn_02083134(void* p) { return true; }

extern "C" void* fn_0208313c(const void*) { return 0; }

extern "C" bool fn_02083144(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02083158(void*) {}

extern "C" void* fn_0208315c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02083164(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048705c, data_10487060, data_1000f58c, Token,
                            data_10485ed4, data_10486d3c, data_1000f57c, Token, data_10485ed0,
                            data_10486d38, data_1000f56c);

extern "C" bool fn_0208316c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
