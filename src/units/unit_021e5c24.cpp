#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e5a1c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021e5a70(void* p) { return true; }

typedef unsigned char u8;

typedef float f32;

extern "C" float fn_03c6fcf0(const float*);

namespace {
struct Source {
    char padding_0[0x268];
    f32 vector[3];
};

struct Target {
    Source* source;
    char padding_4[7];
    u8 flags;
    char padding_C[0x10];
    f32 first;
    f32 second;
};
} // namespace

extern "C" void fn_021e5a78(void* target) {
    Target* self = (Target*)target;
    f32 value = fn_03c6fcf0(self->source->vector);

    self->first = value;
    self->second = value;
    self->flags |= 4;
}

extern "C" unsigned char data_1004ba24[];

extern "C" unsigned char data_1004ba2c[];

extern "C" unsigned char data_1004ba1c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_021e5b90(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1004ba2c;
            key.string = (const char*)data_1004ba24;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004ba1c;
    }
    last_ref = key_ref;
    fn_030e9c7c(self, (char*)self + 24, last_ref);
}

extern "C" unsigned data_104aabac;

extern "C" float data_104aabb0;

extern "C" float data_104aabb4;

extern "C" unsigned data_104aabb8;

extern "C" const float data_1004ba3c;

extern "C" const float data_1004ba40;

extern "C" void fn_021e5c24() {
    data_104aabac = 0;
    data_104aabb0 = data_1004ba3c;
    data_104aabb4 = data_1004ba40;
    data_104aabb8 = 0x8004efu;
}

extern "C" bool fn_021e5c64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e5c70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e5c7c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e5c88(void* p) { return false; }

extern "C" bool fn_021e5c90(void* p) { return false; }

extern "C" bool fn_021e5c98(void* p) { return true; }

extern "C" bool fn_021e5ca0(void* p) { return false; }

extern "C" bool fn_021e5ca8(void* p) { return false; }

extern "C" bool fn_021e5cb0(void* p) { return true; }

extern "C" void* fn_021e5cbc(void*, void*) { return 0; }

extern "C" int fn_021e5cc4(const void*) { return 0; }

extern "C" bool fn_021e5ccc(void* p) { return true; }

extern "C" void* fn_021e5cd4(const void*) { return 0; }

extern "C" bool fn_021e5cdc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e5cf0(void*) {}

extern "C" void* fn_021e5cf4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e5cfc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048881c, data_10488820, data_1004ba00, Token,
                            data_10485ed4, data_10486d3c, data_1004b9f0, Token, data_10485ed0,
                            data_10486d38, data_1004b9e0);

extern "C" bool fn_021e5d04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
