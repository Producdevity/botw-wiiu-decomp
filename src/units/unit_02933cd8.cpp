#include "botw/virtual_child_forwarding.h"
#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0293376c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_029337a8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02933900 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
};

extern "C" void fn_02933900(Opaque_02933900* self, unsigned flags) {
    if (self) {
        self->handle_20.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02933980(void* p) { return true; }

struct Opaque_02933988_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_02933988 {
    unsigned char unknown_00[32];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_02933988_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_10169f20;

extern "C" void fn_02933988(void** object) {
    Opaque_02933988* self = reinterpret_cast<Opaque_02933988*>(object);
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_10169f20, 0);
}

struct Opaque_029339f0_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_029339f0 {
    unsigned char unknown_00[32];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_029339f0_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" int data_10169f2c;

extern "C" void fn_029339f0(void** object) {
    Opaque_029339f0* self = reinterpret_cast<Opaque_029339f0*>(object);
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_10169f2c, 0);
}

extern "C" void fn_02933988(void** object);

extern "C" void fn_029339f0(void** object);

extern "C" int fn_0339a0d0(void* owner);

extern "C" void fn_0339bd58(void* owner);

extern "C" void fn_02933a58(void** object) {
    fn_0339bd58(*object);
    if (fn_0339a0d0(*object) != 0) {
        fn_02933988(object);
        return;
    }
    fn_029339f0(object);
}

struct Opaque_02933ab8_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_02933ab8 {
    void* context;
    unsigned char unknown_04[28];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_02933ab8_vtable* vtable;
};

extern "C" void fn_0339bd70(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" int data_10169f38;

extern "C" void fn_02933ab8(Opaque_02933ab8* self) {
    fn_0339bd70(self->context);
    self->flag = false;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_10169f38, 0);
}

extern "C" bool fn_029343f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029343fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02934408(void* p) { return false; }

extern "C" bool fn_02934410(void* p) { return false; }

extern "C" bool fn_02934418(void* p) { return true; }

extern "C" bool fn_02934420(void* p) { return false; }

extern "C" bool fn_02934428(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02934440(const void* object) {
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

extern "C" void* fn_02934448(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02934468(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02934470(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0293447c(void* storage) {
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

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dfc8, data_1048dfcc, data_10169d04, Token,
                            data_10485ed8, data_10486e88, data_10169cf4, Token, data_10485ed0,
                            data_10486d38, data_10169ce4);

extern "C" bool fn_029344c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
