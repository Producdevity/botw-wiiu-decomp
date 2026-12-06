#include "botw/runtime_type_chain.h"

extern "C" bool fn_026648c0(void* p) { return true; }

typedef int s32;

extern "C" void fn_028e85b4(void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10103d18;

namespace {
struct Object {
    char unknown_0[0x3C];
    char member;
};
} // namespace

extern "C" void fn_02664fbc(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_028e85b4(object);
    registration.second = &data_10263910;
    registration.first = &data_10103d18;
    fn_030ea284(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02665368(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02665374(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02665380(void* p) { return false; }

extern "C" bool fn_02665388(void* p) { return false; }

extern "C" bool fn_02665390(void* p) { return true; }

extern "C" bool fn_02665398(void* p) { return false; }

extern "C" bool fn_026653a0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026653b8(const void* object) {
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

extern "C" void* fn_026653c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026653e0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026653e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02665534(void* p) { return false; }

extern "C" bool fn_02665540(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c2d4, data_1048c2d8, data_10103c64, Pointer,
                            data_1048c218, data_1048c21c, data_10103c04, Pointer, data_10485ed8,
                            data_10486e88, data_10103bf4, Pointer, data_10485ed0, data_10486d38,
                            data_10103be4);

extern "C" bool fn_02665548(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
