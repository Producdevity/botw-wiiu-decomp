#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_027f0bf0(void* object, unsigned flags);

extern "C" void fn_028796a0(void* object, unsigned flags) {
    teardown::destroy<fn_027f0bf0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_027f606c(void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1014bf84;

namespace {
struct Object {
    unsigned char unknown_0[0x260];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0287984c(void* object) {
    Registration registration;

    fn_027f606c(object);
    registration.second = &data_10263910;
    registration.first = &data_1014bf84;
    fn_030ea0cc(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104eadd4;

extern "C" float data_104eadd8;

extern "C" float data_104eaddc;

extern "C" unsigned data_104eade0;

extern "C" const float data_1014bfc8;

extern "C" const float data_1014bfcc;

extern "C" void fn_02879df8() {
    data_104eadd4 = 0;
    data_104eadd8 = data_1014bfc8;
    data_104eaddc = data_1014bfcc;
    data_104eade0 = 0x8004efu;
}

extern "C" bool fn_02879e38(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02879e44(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02879e50(void* p) { return false; }

extern "C" bool fn_02879e58(void* p) { return false; }

extern "C" bool fn_02879e60(void* p) { return true; }

extern "C" bool fn_02879e68(void* p) { return false; }

extern "C" bool fn_02879e70(void* p) { return true; }

extern "C" unsigned fn_02879e88(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_02879e90(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02879eb0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d808, data_1048d80c, data_1014bf38, Pointer,
                            data_1048b1a4, data_1048b1a8, data_1014bf18, Pointer, data_10485ed8,
                            data_10486e88, data_1014bf08, Pointer, data_10485ed0, data_10486d38,
                            data_1014bef8);

extern "C" bool fn_02879ec4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
