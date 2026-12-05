#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0251d984(void*, const void*);

extern "C" unsigned char data_100f9c28[];

extern "C" void* fn_02624128(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0251d984(storage, a);
    *(const void**)((char*)storage + 12) = data_100f9c28;
    *(unsigned*)((char*)storage + 136) = 0;
    *(unsigned char*)((char*)storage + 140) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02624198(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026241ec(void*, void*) { return true; }

extern "C" void fn_02624880(void*) {}

typedef int s32;

extern "C" void fn_0251fd30(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100f9c08;

namespace {
struct Object {
    char padding_88[0x88];
    char member;
};
} // namespace

extern "C" void fn_02624884(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0251fd30(object);
    registration.second = &data_10263910;
    registration.first = &data_100f9c08;
    fn_030e9be0(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02624c0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02624c18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02624c24(void*) { return false; }

extern "C" bool fn_02624c2c(void*) { return false; }

extern "C" bool fn_02624c34(void* p) { return true; }

extern "C" bool fn_02624c3c(void* p) { return false; }

extern "C" bool fn_02624c44(void* p) { return false; }

extern "C" bool fn_02624c4c(void*) { return true; }

extern "C" void fn_02624c54(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02624c64(const void* object) {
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

extern "C" void* fn_02624c6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02624c8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02624c94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c03c, data_1048c040, data_100f9b88, Pointer,
                            data_1048b688, data_1048b684, data_100f9b78, Pointer, data_10485ed8,
                            data_10486e88, data_100f9b68, Pointer, data_10485ed0, data_10486d38,
                            data_100f9b58);

extern "C" bool fn_02624d4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
