#include "botw/runtime_type_chain.h"

extern "C" bool fn_027d05bc(void* p) { return true; }

typedef int s32;

extern "C" void fn_027bdaac(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10133154;

namespace {
struct Object {
    unsigned char unknown_0[0x1A0];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_027d0ffc(void* object) {
    Registration registration;

    fn_027bdaac(object);
    registration.second = &data_10263910;
    registration.first = &data_10133154;
    fn_030e9d18(object, ((Object*)object)->member, &registration.first);
}

extern "C" void fn_027bdd60(int* object);

extern "C" void fn_02b42014(int id);

extern "C" void fn_02b42140(int id, int value);

extern "C" void fn_027d1130(int* object) {
    fn_02b42014(*object);
    fn_02b42140(*object, 0);
    fn_027bdd60(object);
}

extern "C" bool fn_027d1524(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027d1530(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027d153c(void* p) { return false; }

extern "C" bool fn_027d1544(void* p) { return true; }

extern "C" bool fn_027d154c(void* p) { return false; }

extern "C" bool fn_027d1554(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027d1568(const void* object) {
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

extern "C" void* fn_027d1570(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027d1590(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027d1598(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cef8, data_1048cefc, data_101330b8, Pointer,
                            data_1048b4f8, data_1048b4fc, data_10133078, Pointer, data_10485ed8,
                            data_10486e88, data_10133068, Pointer, data_10485ed0, data_10486d38,
                            data_10133058);

extern "C" bool fn_027d15a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
