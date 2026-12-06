#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_0272ff48_2a4 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_0272ff48 {
    unsigned char unknown_0[676];
    Opaque_0272ff48_2a4 member_2a4;
};

extern "C" void fn_0272ff48(Opaque_0272ff48* self, unsigned flags) {
    if (self) {
        if (&self->member_2a4) {
            self->member_2a4.release();
        }
        fn_025c21d0(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_0273051c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02730528(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02730534(void* p) { return false; }

extern "C" bool fn_0273053c(void* p) { return false; }

extern "C" bool fn_02730544(void* p) { return true; }

extern "C" bool fn_0273054c(void* p) { return false; }

extern "C" bool fn_02730554(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0273056c(const void* object) {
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

extern "C" void* fn_02730574(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02730594(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0273059c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027305ac(void* p) { return true; }

extern "C" int fn_027305b4(void* p) { return 9; }

extern "C" bool fn_027305bc(void* p) { return false; }

extern "C" bool fn_027305c8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ca50, data_1048ca54, data_1011fa48, Pointer,
                            data_1048b490, data_1048b494, data_1011fa18, Pointer, data_10485ed8,
                            data_10486e88, data_1011fa08, Pointer, data_10485ed0, data_10486d38,
                            data_1011f9f8);

extern "C" bool fn_027305d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
