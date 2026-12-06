#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_023da2e4(void* object) {
    *(char**)(*(char**)((char*)object + 24)) = (char*)object + 68;
    return 1;
}

namespace {
struct Owner {
    unsigned char unknown_0[0x364];
    unsigned int flags;
};

struct OwnerActiveFlagContext {
    Owner* owner;
    unsigned char unknown_4[0x3D];
    unsigned char active;
};
} // namespace

extern "C" void fn_023da5e4(void* object) {
    OwnerActiveFlagContext* self = static_cast<OwnerActiveFlagContext*>(object);
    if (self->active != 0) {
        self->owner->flags &= ~0x20u;
    }
}

extern "C" unsigned char data_100a472c[];

extern "C" unsigned char data_100a4738[];

extern "C" unsigned char data_100a4710[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_023da604(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100a4738;
            key.string = (const char*)data_100a472c;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9ff4(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100a4710;
    }
    last_ref = key_ref;
    fn_030ea284(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104c2da0;

extern "C" float data_104c2da4;

extern "C" float data_104c2da8;

extern "C" unsigned data_104c2dac;

extern "C" const float data_100a4748;

extern "C" const float data_100a474c;

extern "C" void fn_023da7cc() {
    data_104c2da0 = 0;
    data_104c2da4 = data_100a4748;
    data_104c2da8 = data_100a474c;
    data_104c2dac = 0x8004efu;
}

extern "C" bool fn_023da80c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023da818(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023da824(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023da830(void* p) { return false; }

extern "C" bool fn_023da838(void* p) { return false; }

extern "C" bool fn_023da840(void* p) { return true; }

extern "C" bool fn_023da848(void* p) { return false; }

extern "C" bool fn_023da850(void* p) { return true; }

extern "C" void* fn_023da85c(void*, void*) { return 0; }

extern "C" int fn_023da864(const void*) { return 0; }

extern "C" bool fn_023da86c(void* p) { return true; }

extern "C" void* fn_023da874(const void*) { return 0; }

extern "C" bool fn_023da87c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023da890(void*) {}

extern "C" void* fn_023da894(const void*, unsigned int) { return 0; }

extern "C" bool fn_023da89c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a7c0, data_1048a7c4, data_100a4698, Token,
                            data_10485ed4, data_10486d3c, data_100a4688, Token, data_10485ed0,
                            data_10486d38, data_100a4678);

extern "C" bool fn_023da8a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
