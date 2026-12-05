#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024514f4(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_024515f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_100b9490[];

extern "C" unsigned char data_100b94a4[];

extern "C" unsigned char data_100b94b0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_02451ca0(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100b94a4;
            key.string = (const char*)data_100b9490;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9fac(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b94b0;
    }
    last_ref = key_ref;
    fn_030e9fac(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_02451f5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02451f68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02451f74(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02451f80(void* p) { return false; }

extern "C" bool fn_02451f88(void* p) { return false; }

extern "C" bool fn_02451f90(void* p) { return true; }

extern "C" bool fn_02451f98(void* p) { return false; }

extern "C" bool fn_02451fa0(void* p) { return false; }

extern "C" bool fn_02451fa8(void* p) { return true; }

extern "C" void* fn_02451fb4(void*, void*) { return 0; }

extern "C" int fn_02451fbc(const void*) { return 0; }

extern "C" bool fn_02451fc4(void* p) { return true; }

extern "C" void* fn_02451fcc(const void*) { return 0; }

extern "C" bool fn_02451fd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02451fe8(void*) {}

extern "C" void* fn_02451fec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02451ff4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048aebc, data_1048aec0, data_100b943c, Token,
                            data_10485ed4, data_10486d3c, data_100b942c, Token, data_10485ed0,
                            data_10486d38, data_100b941c);

extern "C" bool fn_02451ffc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
