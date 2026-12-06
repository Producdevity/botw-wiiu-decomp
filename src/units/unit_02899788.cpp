#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02898410(void*, const void*);

extern "C" unsigned char data_10151ad0[];

extern "C" void* fn_02899660(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02898410(storage, a);
    *(const void**)((char*)storage + 12) = data_10151ad0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028996cc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02899720(void*, void*) { return true; }

extern "C" void fn_02899730(void*) {}

typedef int s32;

extern "C" void fn_028986c0(void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10151ab0;

namespace {
struct Object {
    unsigned char unknown_0[0x2C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02899734(void* object) {
    Registration registration;

    fn_028986c0(object);
    registration.second = &data_10263910;
    registration.first = &data_10151ab0;
    fn_030ea23c(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104ec500;

extern "C" float data_104ec504;

extern "C" float data_104ec508;

extern "C" unsigned data_104ec50c;

extern "C" const float data_10151ac8;

extern "C" const float data_10151acc;

extern "C" void fn_02899788() {
    data_104ec500 = 0;
    data_104ec504 = data_10151ac8;
    data_104ec508 = data_10151acc;
    data_104ec50c = 0x8004efu;
}

extern "C" bool fn_028997c8(void*) { return false; }

extern "C" bool fn_028997d0(void*) { return false; }

extern "C" bool fn_028997d8(void* p) { return true; }

extern "C" bool fn_028997e0(void* p) { return false; }

extern "C" bool fn_028997e8(void* p) { return false; }

extern "C" bool fn_028997f0(void*) { return true; }

extern "C" void fn_028997f8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028997fc(const void* object) {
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

extern "C" void* fn_02899804(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02899824(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0289982c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02899924(void* p) { return false; }

extern "C" bool fn_0289992c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d9e0, data_1048d9e4, data_10151aa0, Pointer,
                            data_1048b1b4, data_1048b1b8, data_10151a90, Pointer, data_10485ed8,
                            data_10486e88, data_10151a80, Pointer, data_10485ed0, data_10486d38,
                            data_10151a70);

extern "C" bool fn_02899934(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
