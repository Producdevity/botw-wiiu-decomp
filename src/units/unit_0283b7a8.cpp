#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02834298(void* object, unsigned flags);

extern "C" void fn_0283b260(void* object, unsigned flags) {
    teardown::destroy<fn_02834298, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_028354c8(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10142894;

namespace {
struct Object {
    unsigned char unknown_0[0x50];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0283b754(void* object) {
    Registration registration;

    fn_028354c8(object);
    registration.second = &data_10263910;
    registration.first = &data_10142894;
    fn_030e9b44(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104e8e28;

extern "C" float data_104e8e2c;

extern "C" float data_104e8e30;

extern "C" unsigned data_104e8e34;

extern "C" const float data_101428a8;

extern "C" const float data_101428ac;

extern "C" void fn_0283b7a8() {
    data_104e8e28 = 0;
    data_104e8e2c = data_101428a8;
    data_104e8e30 = data_101428ac;
    data_104e8e34 = 0x8004efu;
}

extern "C" bool fn_0283b7e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0283b7f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0283b800(void* p) { return false; }

extern "C" bool fn_0283b808(void* p) { return false; }

extern "C" bool fn_0283b810(void* p) { return true; }

extern "C" bool fn_0283b818(void* p) { return false; }

extern "C" bool fn_0283b820(void* p) { return false; }

extern "C" bool fn_0283b828(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0283b840(const void* object) {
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

extern "C" void* fn_0283b848(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0283b868(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0283b870(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0283b87c(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d510, data_1048d514, data_10142870, Pointer,
                            data_1048d4c4, data_1048d4c8, data_10142820, Pointer, data_10486fb0,
                            data_1048d4a0, data_10142810, Token, data_10485ed8, data_10486e88,
                            data_10142800, Token, data_10485ed0, data_10486d38, data_101427f0);

extern "C" bool fn_0283b884(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
