#include "botw/runtime_type_chain.h"

extern "C" int data_101251bc;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02787bb0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02757fdc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02787bb0(storage, a);
    *(const void**)((char*)storage + 12) = &data_101251bc;
    void* member = (char*)storage + 44;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

typedef int s32;

extern "C" void fn_02787fa4(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10125198;

namespace {
struct Object {
    char padding_2C[0x2C];
    char member;
};
} // namespace

extern "C" void fn_02758224(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02787fa4(object);
    registration.second = &data_10263910;
    registration.first = &data_10125198;
    fn_030e9aa8(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_027586f0(void* p) { return false; }

extern "C" bool fn_027586f8(void* p) { return false; }

extern "C" bool fn_02758700(void* p) { return true; }

extern "C" bool fn_02758708(void* p) { return false; }

extern "C" bool fn_02758710(void* p) { return false; }

extern "C" bool fn_02758718(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02758730(const void* object) {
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

extern "C" void* fn_02758738(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02758758(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02758760(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02758834(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cbb0, data_1048cbb4, data_10125148, Pointer,
                            data_1048cba8, data_1048cbac, data_10125138, Pointer, data_10485ed8,
                            data_10486e88, data_10125128, Pointer, data_10485ed0, data_10486d38,
                            data_10125118);

extern "C" bool fn_02758844(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
