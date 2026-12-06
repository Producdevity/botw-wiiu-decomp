#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_02534b3c(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10113ec4;

namespace {
struct Object {
    char unknown_0[0xA0];
    char member;
};
} // namespace

extern "C" void fn_026d48a8(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02534b3c(object);
    registration.second = &data_10263910;
    registration.first = &data_10113ec4;
    fn_030e9d18(object, &((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104de79c;

extern "C" float data_104de7a0;

extern "C" float data_104de7a4;

extern "C" unsigned data_104de7a8;

extern "C" const float data_10113ef4;

extern "C" const float data_10113ef8;

extern "C" void fn_026d4ab8() {
    data_104de79c = 0;
    data_104de7a0 = data_10113ef4;
    data_104de7a4 = data_10113ef8;
    data_104de7a8 = 0x8004efu;
}

extern "C" bool fn_026d4af8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d4b04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d4b10(void* p) { return false; }

extern "C" bool fn_026d4b18(void* p) { return false; }

extern "C" bool fn_026d4b20(void* p) { return true; }

extern "C" bool fn_026d4b28(void* p) { return false; }

extern "C" bool fn_026d4b30(void* p) { return true; }

extern "C" unsigned fn_026d4b48(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_026d4b50(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d4b70(void* p) { return false; }

extern "C" bool fn_026d4b84(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b5d0, data_1048b5d4, data_10113e80, Pointer,
                            data_1048b5c8, data_1048b5cc, data_10113e70, Pointer, data_10485ed8,
                            data_10486e88, data_10113e60, Pointer, data_10485ed0, data_10486d38,
                            data_10113e50);

extern "C" bool fn_026d4b8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
