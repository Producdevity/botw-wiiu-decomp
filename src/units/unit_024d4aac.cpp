#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026b3658(void*, const void*);

extern "C" unsigned char data_100ca00c[];

extern "C" void* fn_024d493c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_026b3658(storage, a);
    *(const void**)((char*)storage + 12) = data_100ca00c;
    *(unsigned*)((char*)storage + 124) = 0;
    return storage;
}

extern "C" void fn_026b3778(void* object, unsigned flags);

extern "C" void fn_024d49a8(void* object, unsigned flags) {
    teardown::destroy<fn_026b3778, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_026b40f0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100c9ff0;

namespace {
struct Object {
    char padding_7C[0x7C];
    char member;
};
} // namespace

extern "C" void fn_024d4a0c(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_026b40f0(object);
    registration.second = &data_10263910;
    registration.first = &data_100c9ff0;
    fn_030e9b44(object, &((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104cbd64;

extern "C" float data_104cbd68;

extern "C" float data_104cbd6c;

extern "C" unsigned data_104cbd70;

extern "C" const float data_100ca004;

extern "C" const float data_100ca008;

extern "C" void fn_024d4aac() {
    data_104cbd64 = 0;
    data_104cbd68 = data_100ca004;
    data_104cbd6c = data_100ca008;
    data_104cbd70 = 0x8004efu;
}

extern "C" bool fn_024d4aec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024d4af8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024d4b04(void* p) { return false; }

extern "C" bool fn_024d4b0c(void* p) { return false; }

extern "C" bool fn_024d4b14(void* p) { return true; }

extern "C" bool fn_024d4b1c(void* p) { return false; }

extern "C" bool fn_024d4b24(void* p) { return false; }

extern "C" bool fn_024d4b2c(void* p) { return true; }

extern "C" unsigned fn_024d4b44(void* p) { return *(unsigned*)((char*)p + 24); }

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

extern "C" void* fn_024d4b4c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024d4b6c(void* p) { return false; }

extern "C" bool fn_024d4b80(void* p) { return true; }

extern "C" bool fn_024d4b88(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b2bc, data_1048b2c0, data_100c9fe0, Pointer,
                            data_1048b2b4, data_1048b2b8, data_100c9fd0, Pointer, data_10485ed8,
                            data_10486e88, data_100c9fc0, Pointer, data_10485ed0, data_10486d38,
                            data_100c9fb0);

extern "C" bool fn_024d4b90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
