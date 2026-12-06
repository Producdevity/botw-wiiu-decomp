#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/lookup_scalar.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" const unsigned char data_1016c454[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03458948(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02941eb0_48 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_02941eb0 {
    unsigned char unknown_0[12];
    const void* vtable_c;
    unsigned char unknown_10[44];
    unsigned char handle_3c[4];
    unsigned char unknown_40[8];
    Opaque_02941eb0_48 member_48;
    unsigned char unknown_70[24];
    void* field_88;
};

extern "C" void fn_02941eb0(Opaque_02941eb0* self, unsigned flags) {
    if (self) {
        self->vtable_c = data_1016c454;
        if (self->field_88) {
            fn_03458948(self->field_88);
            self->field_88 = 0;
        }
        if (&self->member_48) {
            self->member_48.release();
        }
        fn_0378da14(self->handle_3c);
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

typedef int s32;

extern "C" void fn_034583fc(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1016c37c;

namespace {
struct Object {
    unsigned char unknown_0[0x88];
    void* component;
};
} // namespace

extern "C" void fn_0294212c(void* object_ptr) {
    Object* object = (Object*)object_ptr;
    fn_037b8284(object, &data_1016c37c, 0);
    void* component = object->component;
    if (component != 0) {
        fn_034583fc(component);
    }
}

extern "C" unsigned char data_1016c414[];

extern "C" unsigned char data_1016c424[];

extern "C" unsigned char data_1016c438[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02943620(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1016c424;
            key.string = (const char*)data_1016c414;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016c438;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_02943fb8(void* owner, const float* input, const void* key) {
    return lookup_copy::store_scalar<2>(owner, input, key);
}

extern "C" bool fn_0294400c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02944180(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0294418c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02944198(void* p) { return false; }

extern "C" bool fn_029441a0(void* p) { return false; }

extern "C" bool fn_029441a8(void* p) { return true; }

extern "C" bool fn_029441b0(void* p) { return false; }

extern "C" bool fn_029441b8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02944468(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02944470(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02944490(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02944498(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e0e4, data_1048e0e0, data_1016c2f0, Token,
                            data_10485ed8, data_10486e88, data_1016c2e0, Token, data_10485ed0,
                            data_10486d38, data_1016c2d0);

extern "C" bool fn_029444a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
