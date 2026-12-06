#include "botw/pointer_array_accessors.h"
#include "botw/safe_string.h"
#include "botw/lookup_scalar.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_10155284[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_034bf948(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_028aca68_Owner {
    unsigned char unknown_00[928];
    void* child;
};

struct Opaque_028aca68 {
    Opaque_028aca68_Owner* owner;
    unsigned char unknown_04[8];
    const void* vtable_c;
    unsigned char unknown_10[56];
    unsigned char handle_48[12];
    unsigned char handle_54[4];
};

extern "C" void fn_028aca68(Opaque_028aca68* self, unsigned flags) {
    if (self) {
        self->vtable_c = data_10155284;
        Opaque_028aca68_Owner* owner = self->owner;
        if (owner->child) {
            fn_034bf948(owner->child);
        }
        fn_0378da14(self->handle_54);
        fn_0378da14(self->handle_48);
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_028acaec(void* p) { return true; }

extern "C" unsigned char data_10155248[];

extern "C" unsigned char data_10155258[];

extern "C" unsigned char data_10155240[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_028aeb08(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10155258;
            key.string = (const char*)data_10155248;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10155240;
    }
    last_ref = key_ref;
    fn_030e9ff4(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_028af368(void* owner, const float* input, const void* key) {
    return lookup_copy::store_scalar<2>(owner, input, key);
}

extern "C" bool fn_028af3bc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028af530(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028af53c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028af548(void* p) { return false; }

extern "C" bool fn_028af550(void* p) { return false; }

extern "C" bool fn_028af558(void* p) { return true; }

extern "C" bool fn_028af560(void* p) { return false; }

extern "C" bool fn_028af568(void* p) { return true; }

extern "C" int fn_028af818(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028af820(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028af840(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028af848(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dad8, data_1048dadc, data_1015509c, Token,
                            data_10485ed8, data_10486e88, data_1015508c, Token, data_10485ed0,
                            data_10486d38, data_1015507c);

extern "C" bool fn_028af854(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
