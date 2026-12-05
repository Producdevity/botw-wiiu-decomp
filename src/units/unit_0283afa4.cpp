#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0283aca8(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027fe7bc(void*, const void*);

extern "C" unsigned char data_101426d4[];

extern "C" void* fn_0283acb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_027fe7bc(storage, arg);
    *(const void**)((char*)storage + 12) = data_101426d4;
    *(unsigned*)((char*)storage + 36) = 0;
    *(unsigned*)((char*)storage + 40) = 4;
    *(unsigned*)((char*)storage + 44) = 4;
    *(unsigned char*)((char*)storage + 48) = 0;
    return storage;
}

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_0283ad2c(void* object, unsigned flags) {
    teardown::destroy<fn_027fe828, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_027fea3c(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101426b8;

namespace {
struct Object {
    unsigned char padding_0[0x24];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0283af50(void* object) {
    Registration registration;

    fn_027fea3c(object);
    registration.second = &data_10263910;
    registration.first = &data_101426b8;
    fn_030e9d18(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104e8e18;

extern "C" float data_104e8e1c;

extern "C" float data_104e8e20;

extern "C" unsigned data_104e8e24;

extern "C" const float data_101426cc;

extern "C" const float data_101426d0;

extern "C" void fn_0283afa4() {
    data_104e8e18 = 0;
    data_104e8e1c = data_101426cc;
    data_104e8e20 = data_101426d0;
    data_104e8e24 = 0x8004efu;
}

extern "C" bool fn_0283afe4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0283aff0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0283affc(void*) { return false; }

extern "C" bool fn_0283b004(void*) { return false; }

extern "C" bool fn_0283b00c(void* p) { return true; }

extern "C" bool fn_0283b014(void* p) { return false; }

extern "C" bool fn_0283b01c(void* p) { return false; }

extern "C" bool fn_0283b024(void*) { return true; }

extern "C" void fn_0283b02c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0283b03c(const void* object) {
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

extern "C" void* fn_0283b044(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0283b064(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0283b06c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d508, data_1048d50c, data_10142658, Pointer,
                            data_1048d0d8, data_1048d0dc, data_10142648, Pointer, data_10485ed8,
                            data_10486e88, data_10142638, Pointer, data_10485ed0, data_10486d38,
                            data_10142628);

extern "C" bool fn_0283b078(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
