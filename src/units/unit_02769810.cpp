#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028e7f84(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_02769428_40 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];
    unsigned char unknown_28[8];
    unsigned char handle_30[4];

    void release() {
        fn_0378da14(handle_30);
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_02769428 {
    unsigned char unknown_0[64];
    Opaque_02769428_40 member_40;
};

extern "C" void fn_02769428(Opaque_02769428* self, unsigned flags) {
    if (self) {
        if (&self->member_40) {
            self->member_40.release();
        }
        fn_028e7f84(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

typedef int s32;

extern "C" void fn_028e85b4(void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10128d04;

namespace {
struct Object {
    unsigned char unknown_0[0x3C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_027697b4(void* object) {
    Registration registration;

    fn_028e85b4(object);
    registration.second = &data_10263910;
    registration.first = &data_10128d04;
    fn_030ea284(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02769a38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02769a44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02769a50(void* p) { return false; }

extern "C" bool fn_02769a58(void* p) { return false; }

extern "C" bool fn_02769a60(void* p) { return true; }

extern "C" bool fn_02769a68(void* p) { return false; }

extern "C" bool fn_02769a70(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02769a88(const void* object) {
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

extern "C" void* fn_02769a90(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02769ab0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02769ab8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02769c18(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cc9c, data_1048cca0, data_10128c84, Pointer,
                            data_1048c218, data_1048c21c, data_10128c44, Pointer, data_10485ed8,
                            data_10486e88, data_10128c34, Pointer, data_10485ed0, data_10486d38,
                            data_10128c24);

extern "C" bool fn_02769c20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
