#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0286322c(void*);

namespace {
struct Object {
    char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_0286b4b0(void* object) {
    fn_0286322c(object);
    ((s32 (*)(void*, s32))((Object*)object)->vtable[71])(object, 0);
}

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" void fn_0383ec68(void*, int, int, void*);

extern "C" s32 data_10149bc0;

extern "C" void fn_0286bad4(void** object) {
    fn_0383ec68(*object, 0x19, 1, 0);
    fn_037b8284(object, &data_10149bc0, 0);
}

extern "C" unsigned data_104ea66c;

extern "C" float data_104ea670;

extern "C" float data_104ea674;

extern "C" unsigned data_104ea678;

extern "C" const float data_10149bd0;

extern "C" const float data_10149bd4;

extern "C" void fn_0286bb24() {
    data_104ea66c = 0;
    data_104ea670 = data_10149bd0;
    data_104ea674 = data_10149bd4;
    data_104ea678 = 0x8004efu;
}

extern "C" bool fn_0286bb64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0286bb70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0286bb7c(void* p) { return false; }

extern "C" bool fn_0286bb84(void* p) { return false; }

extern "C" bool fn_0286bb8c(void* p) { return true; }

extern "C" bool fn_0286bb94(void* p) { return false; }

extern "C" bool fn_0286bb9c(void* p) { return false; }

extern "C" bool fn_0286bba4(void* p) { return true; }

extern "C" unsigned fn_0286bbbc(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_0286bbc4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0286bbe4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d788, data_1048d78c, data_10149ac8, Pointer,
                            data_1048d718, data_1048d71c, data_10149ab8, Pointer, data_10485ed8,
                            data_10486e88, data_10149aa8, Pointer, data_10485ed0, data_10486d38,
                            data_10149a98);

extern "C" bool fn_0286bbf8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
