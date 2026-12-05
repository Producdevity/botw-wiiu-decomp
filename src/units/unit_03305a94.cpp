#include "botw/runtime_tag_query.h"

extern "C" bool fn_03304fa0(void* p) { return false; }

extern "C" bool fn_03304fa8(void* p) { return false; }

extern "C" bool fn_03304fb8(void* p) { return false; }

extern "C" bool fn_03304fc0(void* p) { return false; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_03305138(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 8);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

struct Opaque_03305784;

struct Opaque_03305784_vtable {
    unsigned char unknown_00[60];
    void (*callback)(Opaque_03305784* self);
};
struct Opaque_03305784 {
    unsigned char unknown_00[8];
    unsigned char handle[16];
    unsigned short count;
    unsigned char unknown_1a[2];
    Opaque_03305784_vtable* vtable;
};
extern "C" void fn_0378da14(void* handle);

extern "C" bool fn_03305784(Opaque_03305784* self) {
    void (*callback)(Opaque_03305784*);
    (callback = self->vtable->callback)(self);
    self->count = 0;
    fn_0378da14(self->handle);
    return true;
}

struct Opaque_033057d0;

struct Opaque_033057d0_vtable {
    unsigned char unknown_00[68];
    void (*callback)(Opaque_033057d0* self);
};

struct Opaque_033057d0 {
    unsigned char unknown_00[8];
    unsigned char handle[16];
    unsigned short count;
    unsigned char unknown_1a[2];
    Opaque_033057d0_vtable* vtable;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_033057d0(Opaque_033057d0* self) {
    self->vtable->callback(self);
    unsigned short cleared = 0;
    self->count = cleared;
    fn_0378da14(self->handle);
}

extern "C" unsigned data_104867ac;

extern "C" RuntimeTag data_104868d8;

extern "C" const RuntimeVTable data_102ad6c8;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102ad6c8; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104868d8;
    if (data_104867ac == 0) {
        data_104867ac = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03305ae8(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
