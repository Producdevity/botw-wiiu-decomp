#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_026c3198_30 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_026c3198 {
    unsigned char unknown_0[48];
    Opaque_026c3198_30 member_30;
};

static inline void destroy(Opaque_026c3198* self, unsigned flags) {
    if (self) {
        if (&self->member_30) {
            self->member_30.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_026c3198(void* object, unsigned flags) {
    destroy(static_cast<Opaque_026c3198*>(object), flags);
}

extern "C" bool fn_026c3220(void* p) { return true; }

struct Opaque_026c32d8_vtable {
    unsigned char unknown_00[28];
    void (*release)(void* handle);
};

struct Opaque_026c32d8 {
    unsigned char unknown_00[48];
    unsigned char handle_30[28];
    unsigned char flag_4c;
    unsigned char unknown_4d[3];
    Opaque_026c32d8_vtable* vtable_50;
};

extern "C" void fn_026c3228(void* object);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_026c32d8(Opaque_026c32d8* self) {
    unsigned char cleared = 0;
    self->flag_4c = cleared;
    fn_0378da14(self->handle_30);
    self->vtable_50->release(self->handle_30);
    fn_026c3228(self);
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_02b7a6d4(void*);

namespace {
struct Entry {
    char unknown_0[0xD];
    u8 fallback;
    char unknown_e;
    u8 primary;
};
} // namespace

extern "C" u8 fn_026c3694(void** object) {
    Entry* entry = (Entry*)fn_02b7a6d4(*object);
    u8 result;

    if (entry == 0) {
        return 0U;
    }
    result = entry->primary;
    if (result == 0) {
        result = entry->fallback;
    }
    return result;
}

extern "C" unsigned char data_10111140[];

extern "C" unsigned char data_10111134[];

extern "C" unsigned char data_10111150[];

extern "C" unsigned char data_1011112c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn026c3b9cSelf {
    unsigned char unknown_0[32];
    void* params[4];
};

extern "C" void fn_026c3b9c(Fn026c3b9cSelf* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10111140;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10111134;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10111150;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011112c;
    }
    fn_030e9be0(self, &self->params[3], &key);
}

extern "C" bool fn_026c3d70(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026c3ee4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026c3ef0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026c3efc(void* p) { return false; }

extern "C" bool fn_026c3f04(void* p) { return false; }

extern "C" bool fn_026c3f0c(void* p) { return true; }

extern "C" bool fn_026c3f14(void* p) { return false; }

extern "C" bool fn_026c3f1c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026c4080(const void* object) {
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

extern "C" void* fn_026c4088(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026c40a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026c40b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c5fc, data_1048c600, data_10111090, Token,
                            data_10485ed8, data_10486e88, data_10111080, Token, data_10485ed0,
                            data_10486d38, data_10111070);

extern "C" bool fn_026c40c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
