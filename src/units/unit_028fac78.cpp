#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_028f9a88_38 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_028f9a88 {
    unsigned char unknown_0[56];
    Opaque_028f9a88_38 member_38;
};

extern "C" void fn_028f9a88(Opaque_028f9a88* self, unsigned flags) {
    if (self) {
        if (&self->member_38) {
            self->member_38.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_028f9b20(void* p) { return true; }

typedef int s32;

extern "C" void fn_02b7b6fc(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_1015e470;

extern "C" void fn_028f9db0(void** object) {
    fn_02b7b6fc(*object);
    fn_037b8284(object, &data_1015e470, 0);
}

extern "C" unsigned char fn_03399fdc(void*);

extern "C" void fn_028f9ed4(void* object) { fn_03399fdc(*(void**)object); }

typedef unsigned char u8;

extern "C" void fn_0317f700(void*, int);

extern "C" s32 data_1015e498;

namespace {
struct Type {
    char unknown_0[0x38C];
    void* resource;
};

struct Object {
    Type* type;
    char unknown_4[0x71 - 4];
    u8 enabled;
};
} // namespace

extern "C" void fn_028f9f94(void* object) {
    Object* self = (Object*)object;

    if (self->enabled != 0) {
        void* resource = self->type->resource;
        if (resource != 0) {
            fn_0317f700(resource, 0);
        }
    }
    fn_037b8284(object, &data_1015e498, 0);
}

extern "C" int fn_028f9ff4(void*, void*);

extern "C" int fn_028fa064(void*, void*, int);

extern "C" int fn_0294e318(void*);

namespace {
struct Target {
    char unknown_0[568];
    int state;
};

struct Entity {
    char unknown_0[908];
    Target* target;
};
} // namespace

extern "C" int fn_028fa1f8(void** holder) {
    Entity* entity = (Entity*)*holder;
    Target* target;

    if (fn_0294e318(entity) != 0) {
        return 1;
    }
    target = entity->target;
    if (target != 0 && target->state != 0 && fn_028f9ff4(holder, entity) == 0 &&
        (fn_028fa064(holder, target, 1) != 0 || fn_028fa064(holder, target, 0) != 0 ||
         fn_028fa064(holder, target, 3) != 0)) {
        return 1;
    }
    return 0;
}

extern "C" unsigned char data_1015e504[];

extern "C" unsigned char data_1015e4dc[];

extern "C" unsigned char data_1015e4f0[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_028faa6c(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_1015e4dc;
            key.string = (const char*)data_1015e504;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9d18(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015e4f0;
    }
    last_ref = key_ref;
    fn_030e9d18(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_028faea0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028faeac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028faeb8(void* p) { return false; }

extern "C" bool fn_028faec0(void* p) { return false; }

extern "C" bool fn_028faec8(void* p) { return true; }

extern "C" bool fn_028faed0(void* p) { return false; }

extern "C" bool fn_028faed8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028faef0(const void* object) {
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

extern "C" void* fn_028faef8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028faf18(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028faf20(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dc64, data_1048dc68, data_1015e3bc, Token,
                            data_10485ed8, data_10486e88, data_1015e3ac, Token, data_10485ed0,
                            data_10486d38, data_1015e39c);

extern "C" bool fn_028faf30(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
