#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0242e63c(void* p) { return true; }

extern "C" unsigned char data_100b3708[];

extern "C" unsigned char data_100b371c[];

extern "C" unsigned char data_100b36f4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_030ea11c(void*, void*, void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_0242ee00(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100b371c;
            key.string = (const char*)data_100b3708;
            key_ref = &key;
            fn_030ea23c(self, (char*)self + 36, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ea11c(self, (char*)self + 40, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b36f4;
    }
    last_ref = key_ref;
    fn_030ea284(self, (char*)self + 44, last_ref);
}

extern "C" bool fn_0242f0bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242f0c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0242f0d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242f0e0(void* p) { return false; }

extern "C" bool fn_0242f0e8(void* p) { return false; }

extern "C" bool fn_0242f0f0(void* p) { return true; }

extern "C" bool fn_0242f0f8(void* p) { return false; }

extern "C" bool fn_0242f100(void* p) { return false; }

extern "C" bool fn_0242f108(void* p) { return true; }

extern "C" void* fn_0242f114(void*, void*) { return 0; }

extern "C" int fn_0242f11c(const void*) { return 0; }

extern "C" bool fn_0242f124(void* p) { return true; }

extern "C" void* fn_0242f12c(const void*) { return 0; }

extern "C" bool fn_0242f134(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0242f148(void*) {}

extern "C" void* fn_0242f14c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0242f154(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ad14, data_1048ad18, data_100b3694, Token,
                            data_10485ed4, data_10486d3c, data_100b3674, Token, data_10485ed0,
                            data_10486d38, data_100b3664);

extern "C" bool fn_0242f15c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
