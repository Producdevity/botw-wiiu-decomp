#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02674a24(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_026a17b0 {
    unsigned char unknown_0[44];
    RangedHandle handle_2c;
};

extern "C" void fn_026a17b0(Opaque_026a17b0* self, unsigned flags) {
    if (self) {
        self->handle_2c.release();
        fn_02674a24(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

typedef int s32;

extern "C" void* fn_02674e00(void*, int);

extern "C" void* fn_02674e3c(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1010c9cc;

extern "C" void fn_026a1834(void* object) {
    fn_037b8284(object, &data_1010c9cc, 0);
    fn_02674e00(object, 0);
    fn_02674e3c(object, 0);
}

extern "C" char* fn_0204151c(void*);

extern "C" int fn_02674b2c(void*);

extern "C" void* fn_02674e00(void*, int);

extern "C" void* fn_02674e3c(void*, void*);

extern "C" void fn_03487a04(void*, void*);

extern "C" void fn_03487ae4(void*, void*);

extern "C" void fn_0348da08(void*, int, void*);

extern "C" s32 data_1010c9d4;

namespace {
struct Info {
    char unknown_0[0x3C];
    s32 kind;
};

struct Entity {
    char unknown_0[0xF4];
    void* component;
};
} // namespace

extern "C" void fn_026a1884(void* object) {
    s32 entity = fn_02674b2c(object);
    if ((entity != 0) && (((Info*)fn_0204151c((void*)entity))->kind == 1)) {
        void* component = ((Entity*)entity)->component;
        if (component != 0) {
            fn_0348da08(component, 1, (void*)1);
            fn_03487a04(component, 0);
            fn_03487ae4(component, 0);
        }
    }
    fn_02674e00(object, 0xC);
    fn_02674e3c(object, 0);
    fn_037b8284(object, &data_1010c9d4, 0);
}

extern "C" s32 data_1010ca34;

extern "C" void fn_026a1da8(void* object) {
    fn_037b8284(object, &data_1010ca34, 0);
    fn_02674e00(object, 6);
    fn_02674e3c(object, 0);
}

extern "C" unsigned char data_1010caf0[];

extern "C" unsigned char data_1010cae0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02674a8c(void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_030ea1f4(void*, void*, void*);

struct Fn026a27e4Self {
    unsigned char unknown_0[32];
    void* params[2];
};

extern "C" void fn_026a27e4(Fn026a27e4Self* self) {
    SafeString key;
    fn_02674a8c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_1010caf0;
    if (true) {
        fn_030ea0cc(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1010cae0;
    }
    fn_030ea1f4(self, &self->params[1], &key);
}

extern "C" bool fn_026a2d24(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026a2d30(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026a2d3c(void* p) { return false; }

extern "C" bool fn_026a2d44(void* p) { return false; }

extern "C" bool fn_026a2d4c(void* p) { return true; }

extern "C" bool fn_026a2d54(void* p) { return false; }

extern "C" bool fn_026a2d5c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026a2d74(const void* object) {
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

extern "C" void* fn_026a2d7c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026a2d9c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a2da4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c51c, data_1048c520, data_1010c9bc, Pointer,
                            data_1048c33c, data_1048c340, data_1010c96c, Pointer, data_10485ed8,
                            data_10486e88, data_1010c95c, Pointer, data_10485ed0, data_10486d38,
                            data_1010c94c);

extern "C" bool fn_026a2dc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
