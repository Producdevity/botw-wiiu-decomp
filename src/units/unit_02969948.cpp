#include "botw/runtime_type_chain.h"

extern "C" bool fn_02969144(void* p) { return true; }

struct Opaque_0296914c_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_0296914c {
    void* context;
    unsigned char unknown_04[52];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_55[3];
    Opaque_0296914c_vtable* vtable;
};

extern "C" void fn_0339bd70(void*);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" int data_1016fb9c;

extern "C" void fn_0296914c(Opaque_0296914c* self) {
    fn_0339bd70(self->context);
    self->flag = false;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_1016fb9c, 0);
}

struct Opaque_029691bc_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_029691bc {
    unsigned char unknown_00[56];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_55[3];
    Opaque_029691bc_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" int data_1016fbac;

extern "C" void fn_029691bc(Opaque_029691bc* self) {
    unsigned char cleared = 0;
    self->flag = cleared;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_1016fbac, 0);
}

struct Opaque_02969340_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_02969340 {
    void* context;
    unsigned char unknown_04[52];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_55[3];
    Opaque_02969340_vtable* vtable;
};

extern "C" void fn_0339bd70(void*);

extern "C" int data_1016fbb4;

extern "C" void fn_02969340(Opaque_02969340* self) {
    fn_0339bd70(self->context);
    self->flag = false;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_1016fbb4, 0);
}

struct Opaque_029693b0_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_029693b0 {
    void* context;
    unsigned char unknown_04[52];
    unsigned char handle[28];
    unsigned char flag;
    unsigned char unknown_55[3];
    Opaque_029693b0_vtable* vtable;
};

extern "C" void fn_0339bd58(void*);

extern "C" int data_1016fbbc;

extern "C" void fn_029693b0(Opaque_029693b0* self) {
    fn_0339bd58(self->context);
    self->flag = false;
    fn_0378da14(self->handle);
    self->vtable->release(self->handle);
    fn_037b8284(self, &data_1016fbbc, 0);
}

extern "C" bool fn_02969b5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02969b68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02969b74(void* p) { return false; }

extern "C" bool fn_02969b7c(void* p) { return false; }

extern "C" bool fn_02969b84(void* p) { return true; }

extern "C" bool fn_02969b8c(void* p) { return false; }

extern "C" bool fn_02969b94(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02969bac(const void* object) {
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

extern "C" void* fn_02969bb4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02969bd4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02969bdc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e1d0, data_1048e1d4, data_1016fb6c, Token,
                            data_10485ed8, data_10486e88, data_1016fb5c, Token, data_10485ed0,
                            data_10486d38, data_1016fb4c);

extern "C" bool fn_02969bec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
