#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

struct Opaque_02566794 {
    unsigned char unknown_00[32];
    RangedHandle handle;
};

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_02566794(Opaque_02566794* self, unsigned flags) {
    if (self) {
        self->handle.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02566814(void* p) { return true; }

struct Opaque_0256681c_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_0256681c {
    unsigned char unknown_00[32];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_0256681c_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_100e1490;

extern "C" void fn_0256681c(void* object) {
    Opaque_0256681c* self = static_cast<Opaque_0256681c*>(object);
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_100e1490, 0);
}

struct Opaque_02566884_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_02566884 {
    unsigned char unknown_00[32];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_02566884_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" int data_100e149c;

extern "C" void fn_02566884(void* object) {
    Opaque_02566884* self = static_cast<Opaque_02566884*>(object);
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_100e149c, 0);
}

extern "C" void fn_0256681c(void*);

extern "C" void fn_02566884(void*);

extern "C" int fn_0339a0d0(void*);

extern "C" void fn_0339bd58(void*);

extern "C" int fn_0379a9ac(void*);

extern "C" void fn_025668ec(void** object) {
    void* owner = *object;
    fn_0339bd58(owner);
    if (fn_0379a9ac(owner) != 0 || fn_0339a0d0(owner) != 0) {
        fn_0256681c(object);
        return;
    }
    fn_02566884(object);
}

struct Opaque_02566970_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_02566970 {
    void* context;
    unsigned char unknown_04[28];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_02566970_vtable* vtable;
};

extern "C" void fn_0339bd70(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" int data_100e14a8;

extern "C" void fn_02566970(Opaque_02566970* self) {
    fn_0339bd70(self->context);
    self->flag = false;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_100e14a8, 0);
}

struct Opaque_025669e0_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_025669e0 {
    void* context;
    unsigned char unknown_04[28];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_3d[3];
    Opaque_025669e0_vtable* vtable;
};

extern "C" void fn_0339bd70(void*);

extern "C" int data_100e14b4;

extern "C" void fn_025669e0(Opaque_025669e0* self) {
    fn_0339bd70(self->context);
    self->flag = false;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_100e14b4, 0);
}

extern "C" unsigned data_104d0e3c;

extern "C" float data_104d0e40;

extern "C" float data_104d0e44;

extern "C" unsigned data_104d0e48;

extern "C" const float data_100e14d8;

extern "C" const float data_100e14dc;

extern "C" void fn_02566b78() {
    data_104d0e3c = 0;
    data_104d0e40 = data_100e14d8;
    data_104d0e44 = data_100e14dc;
    data_104d0e48 = 0x8004efu;
}

extern "C" bool fn_02566bb8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02566bc4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02566bd0(void* p) { return false; }

extern "C" bool fn_02566bd8(void* p) { return false; }

extern "C" bool fn_02566be0(void* p) { return true; }

extern "C" bool fn_02566be8(void* p) { return false; }

extern "C" bool fn_02566bf0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02566c08(const void* object) {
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

extern "C" void* fn_02566c10(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02566c30(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02566c38(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ba68, data_1048ba6c, data_100e1460, Token,
                            data_10485ed8, data_10486e88, data_100e1450, Token, data_10485ed0,
                            data_10486d38, data_100e1440);

extern "C" bool fn_02566c48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
