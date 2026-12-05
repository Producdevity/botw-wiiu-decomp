#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021142fc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02114350(void* p) { return true; }

extern "C" unsigned char data_10025038[];

extern "C" unsigned char data_10025040[];

extern "C" unsigned char data_10025050[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02114b90(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10025040;
            key.string = (const char*)data_10025038;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10025050;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_02114e4c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02114e58(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02114e64(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02114e70(void* p) { return false; }

extern "C" bool fn_02114e78(void* p) { return false; }

extern "C" bool fn_02114e80(void* p) { return true; }

extern "C" bool fn_02114e88(void* p) { return false; }

extern "C" bool fn_02114e90(void* p) { return false; }

extern "C" bool fn_02114e98(void* p) { return true; }

extern "C" void* fn_02114ea4(void*, void*) { return 0; }

extern "C" int fn_02114eac(const void*) { return 0; }

extern "C" bool fn_02114eb4(void* p) { return true; }

extern "C" void* fn_02114ebc(const void*) { return 0; }

extern "C" bool fn_02114ec4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02114ed8(void*) {}

extern "C" void* fn_02114edc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02114ee4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104879c4, data_104879c0, data_10024f80, Token,
                            data_10485ed4, data_10486d3c, data_10024f70, Token, data_10485ed0,
                            data_10486d38, data_10024f60);

extern "C" bool fn_02114eec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
