#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" float data_101636c8;

extern "C" int data_10163750;

extern "C" void* fn_029128b4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02914d08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029128b4(storage, a);
    *(const void**)((char*)storage + 12) = &data_10163750;
    *(unsigned*)((char*)storage + 32) = 0;
    *(float*)((char*)storage + 36) = data_101636c8;
    *(unsigned char*)((char*)storage + 40) = 0;
    *(unsigned char*)((char*)storage + 41) = 0;
    *(unsigned char*)((char*)storage + 42) = 0;
    *(unsigned char*)((char*)storage + 43) = 1;
    return storage;
}

extern "C" void fn_02912918(void* object, unsigned flags);

extern "C" void fn_02914d94(void* object, unsigned flags) {
    teardown::destroy<fn_02912918, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02912b28(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101636cc;

namespace {
struct Fn02914ee0Self {
    char unknown_0[0x20];
    char member_20[1];
};

struct Fn02914ee0Self2 {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02914ee0(void* object) {
    Fn02914ee0Self2 pair;

    fn_02912b28(object);
    pair.second = &data_10263910;
    pair.first = &data_101636cc;
    fn_030e9be0(object, static_cast<Fn02914ee0Self*>(object)->member_20, &pair.first);
}

extern "C" unsigned data_104f0f08;

extern "C" float data_104f0f0c;

extern "C" float data_104f0f10;

extern "C" unsigned data_104f0f14;

extern "C" const float data_10163748;

extern "C" const float data_1016374c;

extern "C" void fn_02915358() {
    data_104f0f08 = 0;
    data_104f0f0c = data_10163748;
    data_104f0f10 = data_1016374c;
    data_104f0f14 = 0x8004efu;
}

extern "C" bool fn_02915398(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029153a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029153b0(void*) { return false; }

extern "C" bool fn_029153b8(void*) { return false; }

extern "C" bool fn_029153c0(void* p) { return true; }

extern "C" bool fn_029153c8(void* p) { return false; }

extern "C" bool fn_029153d0(void*) { return true; }

extern "C" void fn_029153d8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029153e8(const void* object) {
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

extern "C" void* fn_029153f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02915410(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02915418(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ddac, data_1048ddb0, data_101636b8, Pointer,
                            data_1048dd74, data_1048dd78, data_101636a8, Pointer, data_10485ed8,
                            data_10486e88, data_10163698, Pointer, data_10485ed0, data_10486d38,
                            data_10163688);

extern "C" bool fn_02915424(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
