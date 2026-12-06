#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_0250e420_2a8 {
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

struct Opaque_0250e420 {
    unsigned char unknown_0[680];
    Opaque_0250e420_2a8 member_2a8;
};

extern "C" void fn_0250e420(Opaque_0250e420* self, unsigned flags) {
    if (self) {
        if (&self->member_2a8) {
            self->member_2a8.release();
        }
        fn_025c21d0(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_0317f638(void* resource);

extern "C" void fn_025c6c00(void* object);

extern "C" void fn_0250e884(void** object) {
    void* resource = *(void**)((char*)*object + 0x38C);
    if (resource != 0) {
        fn_0317f638(resource);
    }
    fn_025c6c00(object);
}

extern "C" void fn_025c7b60(void** object);

extern "C" void fn_0250e984(void** object) {
    void* resource = *(void**)((char*)*object + 0x38C);
    if (resource != 0) {
        fn_0317f638(resource);
    }
    fn_025c7b60(object);
}

extern "C" void* const data_100d3c98[];

extern "C" void* fn_0250eaa8(void* p, int index) { return data_100d3c98[index]; }

extern "C" bool fn_0250efa0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0250efac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0250efb8(void* p) { return false; }

extern "C" bool fn_0250efc0(void* p) { return false; }

extern "C" bool fn_0250efc8(void* p) { return true; }

extern "C" bool fn_0250efd0(void* p) { return false; }

extern "C" bool fn_0250efd8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0250eff0(const void* object) {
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

extern "C" void* fn_0250eff8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0250f018(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0250f020(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0250f030(void* p) { return true; }

extern "C" bool fn_0250f038(void* p) { return false; }

extern "C" bool fn_0250f044(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b5f8, data_1048b5fc, data_100d3c48, Pointer,
                            data_1048b490, data_1048b494, data_100d3c08, Pointer, data_10485ed8,
                            data_10486e88, data_100d3bf8, Pointer, data_10485ed0, data_10486d38,
                            data_100d3be8);

extern "C" bool fn_0250f04c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
