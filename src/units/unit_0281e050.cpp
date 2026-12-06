#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_0281d71c {
    unsigned char unknown_0[104];
    RangedHandle handle_68;
};

extern "C" void fn_0281d71c(Opaque_0281d71c* self, unsigned flags) {
    if (self) {
        self->handle_68.release();
        fn_027fe828(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_02b37068(void* object);

extern "C" bool fn_0281dfa4(void* self) {
    if (*(char*)((char*)self + 132) == 0) {
        if (fn_02b37068((char*)self + 104))
            return true;
    }
    return false;
}

extern "C" unsigned data_104e7f38;

extern "C" float data_104e7f3c;

extern "C" float data_104e7f40;

extern "C" unsigned data_104e7f44;

extern "C" const float data_1013e5f8;

extern "C" const float data_1013e5fc;

extern "C" void fn_0281e050() {
    data_104e7f38 = 0;
    data_104e7f3c = data_1013e5f8;
    data_104e7f40 = data_1013e5fc;
    data_104e7f44 = 0x8004efu;
}

extern "C" bool fn_0281e090(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0281e09c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0281e0a8(void* p) { return false; }

extern "C" bool fn_0281e0b0(void* p) { return false; }

extern "C" bool fn_0281e0b8(void* p) { return true; }

extern "C" bool fn_0281e0c0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0281e0d8(const void* object) {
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

extern "C" void* fn_0281e0e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0281e100(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0281e108(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0281e118(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d368, data_1048d36c, data_1013e524, Pointer,
                            data_1048d0d8, data_1048d0dc, data_1013e4c4, Pointer, data_10485ed8,
                            data_10486e88, data_1013e4b4, Pointer, data_10485ed0, data_10486d38,
                            data_1013e4a4);

extern "C" bool fn_0281e120(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
