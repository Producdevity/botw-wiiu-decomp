#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_02614c9c_4c {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_02614c9c_0 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
    unsigned char unknown_3c[16];
    Opaque_02614c9c_4c member_4c;

    void release() {
        if (&member_4c) {
            member_4c.release();
        }
        handle_20.release();
        fn_037b7d90(this, 0);
    }
};

struct Opaque_02614c9c {
    Opaque_02614c9c_0 member_0;
};

static inline void destroy(Opaque_02614c9c* self, unsigned flags) {
    if (self) {
        if (&self->member_0) {
            self->member_0.release();
        }
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_02614c9c(void* object, unsigned flags) {
    destroy(static_cast<Opaque_02614c9c*>(object), flags);
}

extern "C" bool fn_02614d6c(void* p) { return true; }

extern "C" unsigned char data_100f7004[];

extern "C" unsigned char data_100f7018[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_02614fc8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f7004;
        fn_030e9be0(self, (char*)self + 128, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f7018;
    }
    fn_030ea0cc(self, (char*)self + 132, &key);
}

extern "C" void fn_02615158(void* object) {
    *(float*)((char*)object + 136) = *(float*)(*(char**)object + 628);
}

extern "C" bool fn_026151bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026151c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026151d4(void*) { return false; }

extern "C" bool fn_026151dc(void*) { return false; }

extern "C" bool fn_026151e4(void* p) { return true; }

extern "C" bool fn_026151ec(void* p) { return false; }

extern "C" bool fn_026151f4(void*) { return true; }

extern "C" void fn_026151fc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0261520c(const void* object) {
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

extern "C" void* fn_02615214(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02615234(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0261523c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bf8c, data_1048bf90, data_100f6ff0, Pointer,
                            data_1048b260, data_1048b25c, data_100f6fe0, Pointer, data_10485ed8,
                            data_10486e88, data_100f6fd0, Pointer, data_10485ed0, data_10486d38,
                            data_100f6fc0);

extern "C" bool fn_0261524c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
