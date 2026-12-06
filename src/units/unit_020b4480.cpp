#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020b3f9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020b3ff0(void* p) { return true; }

typedef unsigned char u8;

extern "C" void fn_029fcb58(void*, void*);

extern "C" void* data_10463578;

namespace {
struct RegistrationOwner {
    void* owner;
    char unknown_4[0x20];
    u8 registered;
};
} // namespace

extern "C" void fn_020b4398(void* object) {
    if (static_cast<RegistrationOwner*>(object)->registered != 0) {
        if (data_10463578 != 0) {
            fn_029fcb58(data_10463578, static_cast<RegistrationOwner*>(object)->owner);
        }
        static_cast<RegistrationOwner*>(object)->registered = 0;
    }
}

extern "C" unsigned char data_10014f40[];

extern "C" unsigned char data_10014f50[];

extern "C" unsigned char data_10014f48[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_020b43ec(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10014f50;
            key.string = (const char*)data_10014f40;
            key_ref = &key;
            fn_030e9ff4(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9fac(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10014f48;
    }
    last_ref = key_ref;
    fn_030e9fac(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_020b44d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020b44e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020b44ec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020b44f8(void* p) { return false; }

extern "C" bool fn_020b4500(void* p) { return false; }

extern "C" bool fn_020b4508(void* p) { return true; }

extern "C" bool fn_020b4510(void* p) { return false; }

extern "C" bool fn_020b4518(void* p) { return false; }

extern "C" bool fn_020b4520(void* p) { return true; }

extern "C" void* fn_020b452c(void*, void*) { return 0; }

extern "C" int fn_020b4534(const void*) { return 0; }

extern "C" bool fn_020b453c(void* p) { return true; }

extern "C" void* fn_020b4544(const void*) { return 0; }

extern "C" bool fn_020b454c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020b4560(void*) {}

extern "C" void* fn_020b4564(const void*, unsigned int) { return 0; }

extern "C" bool fn_020b456c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487280, data_1048727c, data_10014e80, Token,
                            data_10485ed4, data_10486d3c, data_10014e70, Token, data_10485ed0,
                            data_10486d38, data_10014e60);

extern "C" bool fn_020b4574(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
