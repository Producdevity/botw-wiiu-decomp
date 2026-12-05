#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02965340(void*, const void*);

extern "C" unsigned char data_1016f1a4[];

extern "C" void* fn_02964f08(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(56);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02965340(storage, a);
    *(const void**)((char*)storage + 12) = data_1016f1a4;
    *(unsigned*)((char*)storage + 48) = 0;
    *(unsigned*)((char*)storage + 52) = 0;
    return storage;
}

extern "C" void fn_029653d0(void* object, unsigned flags);

extern "C" void fn_02964f78(void* object, unsigned flags) {
    teardown::destroy<fn_029653d0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02965930(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1016f188;

namespace {
struct Object {
    unsigned char padding_0[0x30];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02965054(void* object) {
    Registration registration;

    fn_02965930(object);
    registration.second = &data_10263910;
    registration.first = &data_1016f188;
    fn_030e9be0(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104f33dc;

extern "C" float data_104f33e0;

extern "C" float data_104f33e4;

extern "C" unsigned data_104f33e8;

extern "C" const float data_1016f198;

extern "C" const float data_1016f1a0;

extern "C" void fn_02965170() {
    data_104f33dc = 0;
    data_104f33e0 = data_1016f198;
    data_104f33e4 = data_1016f1a0;
    data_104f33e8 = 0x8004efu;
}

extern "C" bool fn_029651b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029651bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029651c8(void*) { return false; }

extern "C" bool fn_029651d0(void*) { return false; }

extern "C" bool fn_029651d8(void* p) { return true; }

extern "C" bool fn_029651e0(void* p) { return false; }

extern "C" bool fn_029651e8(void* p) { return false; }

extern "C" bool fn_029651f0(void*) { return true; }

extern "C" void fn_029651f8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02965208(const void* object) {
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

extern "C" void* fn_02965210(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02965230(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02965238(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e1a8, data_1048e1ac, data_1016f168, Pointer,
                            data_1048e1a0, data_1048e1a4, data_1016f158, Pointer, data_10485ed8,
                            data_10486e88, data_1016f148, Pointer, data_10485ed0, data_10486d38,
                            data_1016f138);

extern "C" bool fn_02965244(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
