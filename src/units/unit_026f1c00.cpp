#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_026f02ec_4c {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_026f02ec_0 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
    unsigned char unknown_3c[16];
    Opaque_026f02ec_4c member_4c;

    void release() {
        if (&member_4c) {
            member_4c.release();
        }
        handle_20.release();
        fn_037b7d90(this, 0);
    }
};

struct Opaque_026f02ec {
    Opaque_026f02ec_0 member_0;
};

extern "C" void fn_026f02ec(Opaque_026f02ec* self, unsigned flags) {
    if (self) {
        if (&self->member_0) {
            self->member_0.release();
        }
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_026f03bc(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026f1c74(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_026f1ca0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026f1cac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026f1cb8(void* p) { return false; }

extern "C" bool fn_026f1cc0(void* p) { return false; }

extern "C" bool fn_026f1cc8(void* p) { return true; }

extern "C" bool fn_026f1cd0(void* p) { return false; }

extern "C" bool fn_026f1cd8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026f1cf0(const void* object) {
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

extern "C" void* fn_026f1cf8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026f1d18(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026f1d20(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c818, data_1048c814, data_10118f0c, Pointer,
                            data_1048b260, data_1048b25c, data_10118efc, Pointer, data_10485ed8,
                            data_10486e88, data_10118eec, Pointer, data_10485ed0, data_10486d38,
                            data_10118edc);

extern "C" bool fn_026f1d30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
