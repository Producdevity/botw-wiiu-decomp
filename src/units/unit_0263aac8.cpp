#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

typedef signed char s8;

typedef int s32;

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_100fd0d4;

namespace {
struct Object {
    char unknown_0[0x24];
    s8* flag;
};
} // namespace

extern "C" void fn_0263a2d0(void* object) {
    fn_037b8284(object, &data_100fd0d4, 0);
    *((Object*)object)->flag = 1;
}

extern "C" unsigned data_104d82e0;

extern "C" float data_104d82e4;

extern "C" float data_104d82e8;

extern "C" unsigned data_104d82ec;

extern "C" const float data_100fd208;

extern "C" const float data_100fd20c;

extern "C" void fn_0263aac8() {
    data_104d82e0 = 0;
    data_104d82e4 = data_100fd208;
    data_104d82e8 = data_100fd20c;
    data_104d82ec = 0x8004efu;
}

extern "C" bool fn_0263ab08(void* p) { return false; }

extern "C" bool fn_0263ab10(void* p) { return false; }

extern "C" bool fn_0263ab18(void* p) { return true; }

extern "C" bool fn_0263ab20(void* p) { return false; }

extern "C" bool fn_0263ab28(void* p) { return false; }

extern "C" bool fn_0263ab30(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0263ab48(const void* object) {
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

extern "C" void* fn_0263ab50(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0263ab70(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0263ab78(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_10488980, data_10488984, data_100fd070, Pointer,
                               data_10488988, data_1048898c, data_100fd080, Pointer, data_10485ecc,
                               data_10487120, data_100fd040);

extern "C" bool fn_0263abfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0263acb8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
