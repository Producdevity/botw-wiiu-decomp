#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_027fb01c(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_0290849c {
    unsigned char unknown_0[356];
    RangedHandle handle_164;
};

extern "C" void fn_0290849c(Opaque_0290849c* self, unsigned flags) {
    if (self) {
        self->handle_164.release();
        fn_027fb01c(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02909de4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02909df0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02909dfc(void* p) { return false; }

extern "C" bool fn_02909e04(void* p) { return false; }

extern "C" bool fn_02909e0c(void* p) { return true; }

extern "C" bool fn_02909e14(void* p) { return false; }

extern "C" bool fn_02909e1c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02909e34(const void* object) {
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

extern "C" void* fn_02909e3c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02909e5c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02909e64(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_02909e74(void* p) { *((unsigned char*)p + 40) = 0; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dd28, data_1048dd24, data_1016107c, Pointer,
                            data_1048bb18, data_1048bb1c, data_1016101c, Pointer, data_10485ed8,
                            data_10486e88, data_1016100c, Pointer, data_10485ed0, data_10486d38,
                            data_10160ffc);

extern "C" bool fn_02909e84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
