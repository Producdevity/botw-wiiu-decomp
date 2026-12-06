#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" float data_101641d8;

extern "C" int data_10164240;

extern "C" void* fn_029128b4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029174ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029128b4(storage, a);
    *(const void**)((char*)storage + 12) = &data_10164240;
    *(unsigned*)((char*)storage + 32) = 0;
    *(float*)((char*)storage + 36) = data_101641d8;
    *(unsigned char*)((char*)storage + 40) = 0;
    *(unsigned char*)((char*)storage + 41) = 0;
    *(unsigned char*)((char*)storage + 42) = 0;
    return storage;
}

extern "C" void fn_02912918(void* object, unsigned flags);

extern "C" void fn_02917570(void* object, unsigned flags) {
    teardown::destroy<fn_02912918, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02912b28(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101641dc;

namespace {
struct Fn029176e4Self {
    char unknown_0[0x20];
    char member_20[1];
};

struct Fn029176e4Self2 {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_029176e4(void* object) {
    Fn029176e4Self2 pair;

    fn_02912b28(object);
    pair.second = &data_10263910;
    pair.first = &data_101641dc;
    fn_030e9be0(object, static_cast<Fn029176e4Self*>(object)->member_20, &pair.first);
}

extern "C" unsigned data_104f0f88;

extern "C" float data_104f0f8c;

extern "C" float data_104f0f90;

extern "C" unsigned data_104f0f94;

extern "C" const float data_10164238;

extern "C" const float data_1016423c;

extern "C" void fn_02917a7c() {
    data_104f0f88 = 0;
    data_104f0f8c = data_10164238;
    data_104f0f90 = data_1016423c;
    data_104f0f94 = 0x8004efu;
}

extern "C" bool fn_02917abc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02917ac8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02917ad4(void* p) { return false; }

extern "C" bool fn_02917adc(void* p) { return false; }

extern "C" bool fn_02917ae4(void* p) { return true; }

extern "C" bool fn_02917aec(void* p) { return false; }

extern "C" bool fn_02917af4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02917b0c(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02917b14(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02917b34(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02917b3c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ddec, data_1048ddf0, data_101641c8, Pointer,
                            data_1048dd74, data_1048dd78, data_101641b8, Pointer, data_10485ed8,
                            data_10486e88, data_101641a8, Pointer, data_10485ed0, data_10486d38,
                            data_10164198);

extern "C" bool fn_02917b4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
