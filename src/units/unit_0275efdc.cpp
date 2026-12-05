#include "botw/virtual_child_forwarding.h"
#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0275e9d4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0275ea10(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_0275eb78 {
    unsigned char unknown_0[36];
    RangedHandle handle_24;
};

extern "C" void fn_0275eb78(Opaque_0275eb78* self, unsigned flags) {
    if (self) {
        self->handle_24.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_0275ebf8(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_0339bd70(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" f32 data_101267b4;

extern "C" s32 data_101267b8;

namespace {
struct Object {
    void* owner;
    char padding_4[0x4C];
    f32 value_50;
};
} // namespace

extern "C" void fn_0275ec00(void* object) {
    fn_0339bd70(((Object*)object)->owner);
    ((Object*)object)->value_50 = data_101267b4;
    fn_037b8284(object, &data_101267b8, 0);
}

struct Opaque_0275ed24_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_0275ed24 {
    void* context;
    unsigned char unknown_04[32];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_41[3];
    Opaque_0275ed24_vtable* vtable;
};

extern "C" void fn_0339bd70(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_101267e0;

extern "C" void fn_0275ed24(Opaque_0275ed24* self) {
    fn_0339bd70(self->context);
    self->flag = false;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_101267e0, 0);
}

extern "C" unsigned char data_1012681c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0275ef94(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1012681c;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" bool fn_0275f6f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0275f700(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0275f70c(void* p) { return false; }

extern "C" bool fn_0275f714(void* p) { return false; }

extern "C" bool fn_0275f71c(void* p) { return true; }

extern "C" bool fn_0275f724(void* p) { return false; }

extern "C" bool fn_0275f72c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0275f744(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0275f74c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0275f76c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0275f774(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0275f780(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cc08, data_1048cc0c, data_10126598, Token,
                            data_10485ed8, data_10486e88, data_10126588, Token, data_10485ed0,
                            data_10486d38, data_10126578);

extern "C" bool fn_0275f7c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
