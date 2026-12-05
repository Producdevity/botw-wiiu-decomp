#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0240306c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_024030c0(void* p) { return true; }

extern "C" unsigned char data_100aab64[];

extern "C" unsigned char data_100aab54[];

extern "C" unsigned char data_100aab4c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02403350(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100aab54;
            key.string = (const char*)data_100aab64;
            key_ref = &key;
            fn_030e9aa8(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9aa8(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100aab4c;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 32, last_ref);
}

extern "C" bool fn_02403424(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02403430(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0240343c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02403448(void* p) { return false; }

extern "C" bool fn_02403450(void* p) { return false; }

extern "C" bool fn_02403458(void* p) { return true; }

extern "C" bool fn_02403460(void* p) { return false; }

extern "C" bool fn_02403468(void* p) { return false; }

extern "C" bool fn_02403470(void* p) { return true; }

extern "C" void* fn_0240347c(void*, void*) { return 0; }

extern "C" int fn_02403484(const void*) { return 0; }

extern "C" bool fn_0240348c(void* p) { return true; }

extern "C" void* fn_02403494(const void*) { return 0; }

extern "C" bool fn_0240349c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024034b0(void*) {}

extern "C" void* fn_024034b4(const void*, unsigned int) { return 0; }

extern "C" bool fn_024034bc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a9d0, data_1048a9d4, data_100aab3c, Token,
                            data_10485ed4, data_10486d3c, data_100aab2c, Token, data_10485ed0,
                            data_10486d38, data_100aab1c);

extern "C" bool fn_024034c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
