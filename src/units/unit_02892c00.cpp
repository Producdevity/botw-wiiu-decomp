#include "botw/virtual_child_forwarding.h"
#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028925d4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_028927f4_30 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_028927f4 {
    unsigned char unknown_0[48];
    Opaque_028927f4_30 member_30;
};

extern "C" void fn_028927f4(Opaque_028927f4* self, unsigned flags) {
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

extern "C" bool fn_0289287c(void* p) { return true; }

typedef int s32;

extern "C" void fn_028986c0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1014ff9c;

namespace {
struct Object {
    unsigned char unknown_0[0x2C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02892a10(void* object) {
    Registration registration;

    fn_028986c0(object);
    registration.second = &data_10263910;
    registration.first = &data_1014ff9c;
    fn_030e9b44(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104ec290;

extern "C" float data_104ec294;

extern "C" float data_104ec298;

extern "C" unsigned data_104ec29c;

extern "C" const float data_1014ffb8;

extern "C" const float data_1014ffbc;

extern "C" void fn_02892c00() {
    data_104ec290 = 0;
    data_104ec294 = data_1014ffb8;
    data_104ec298 = data_1014ffbc;
    data_104ec29c = 0x8004efu;
}

extern "C" bool fn_02892c40(void* p) { return false; }

extern "C" bool fn_02892c48(void* p) { return false; }

extern "C" bool fn_02892c50(void* p) { return true; }

extern "C" bool fn_02892c58(void* p) { return false; }

extern "C" bool fn_02892c60(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02892c6c(const void* object) {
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

extern "C" void* fn_02892c74(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02892c94(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02892c9c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02892d94(void* p) { return false; }

extern "C" bool fn_02892d9c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d950, data_1048d954, data_1014ff58, Pointer,
                            data_1048b1b4, data_1048b1b8, data_1014ff28, Pointer, data_10485ed8,
                            data_10486e88, data_1014ff18, Pointer, data_10485ed0, data_10486d38,
                            data_1014ff08);

extern "C" bool fn_02892da4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
