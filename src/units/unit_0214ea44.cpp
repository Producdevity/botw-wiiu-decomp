#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0214e3f8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0214e44c(void* p) { return true; }

extern "C" unsigned char data_1002e3ac[];

extern "C" unsigned char data_1002e3b8[];

extern "C" unsigned char data_1002e3c4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_0214e984(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1002e3b8;
            key.string = (const char*)data_1002e3ac;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002e3c4;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_0214eaa4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0214eab0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0214eabc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0214eac8(void* p) { return false; }

extern "C" bool fn_0214ead0(void* p) { return false; }

extern "C" bool fn_0214ead8(void* p) { return true; }

extern "C" bool fn_0214eae0(void* p) { return false; }

extern "C" bool fn_0214eae8(void* p) { return false; }

extern "C" bool fn_0214eaf0(void* p) { return true; }

extern "C" void* fn_0214eafc(void*, void*) { return 0; }

extern "C" int fn_0214eb04(const void*) { return 0; }

extern "C" bool fn_0214eb0c(void* p) { return true; }

extern "C" void* fn_0214eb14(const void*) { return 0; }

extern "C" bool fn_0214eb1c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0214eb30(void*) {}

extern "C" void* fn_0214eb34(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214eb3c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487d74, data_10487d70, data_1002e380, Token,
                            data_10485ed4, data_10486d3c, data_1002e370, Token, data_10485ed0,
                            data_10486d38, data_1002e360);

extern "C" bool fn_0214eb44(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
