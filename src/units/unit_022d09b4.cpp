#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022cfeb0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022cff04(void* p) { return true; }

extern "C" unsigned char data_1007744c[];

extern "C" unsigned char data_1007743c[];

extern "C" unsigned char data_10077458[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_022d0920(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1007743c;
            key.string = (const char*)data_1007744c;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10077458;
    }
    last_ref = key_ref;
    fn_030e9aa8(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_022d0bdc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022d0be8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022d0bf4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022d0c00(void* p) { return false; }

extern "C" bool fn_022d0c08(void* p) { return false; }

extern "C" bool fn_022d0c10(void* p) { return true; }

extern "C" bool fn_022d0c18(void* p) { return false; }

extern "C" bool fn_022d0c20(void* p) { return false; }

extern "C" bool fn_022d0c28(void* p) { return true; }

extern "C" void* fn_022d0c34(void*, void*) { return 0; }

extern "C" int fn_022d0c3c(const void*) { return 0; }

extern "C" bool fn_022d0c44(void* p) { return true; }

extern "C" void* fn_022d0c4c(const void*) { return 0; }

extern "C" bool fn_022d0c54(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022d0c68(void*) {}

extern "C" void* fn_022d0c6c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022d0c74(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104898d0, data_104898cc, data_10077380, Token,
                            data_10485ed4, data_10486d3c, data_10077370, Token, data_10485ed0,
                            data_10486d38, data_10077360);

extern "C" bool fn_022d0c7c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
