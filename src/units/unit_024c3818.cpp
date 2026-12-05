#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02898410(void*, const void*);

extern "C" unsigned char data_100c7cdc[];

extern "C" void* fn_024c3414(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02898410(storage, a);
    *(const void**)((char*)storage + 12) = data_100c7cdc;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024c3480(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024c34d4(void*, void*) { return true; }

extern "C" void fn_024c37c0(void*) {}

typedef int s32;

extern "C" void fn_028986c0(void*);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100c7cc4;

namespace {
struct Object {
    char padding_2C[0x2C];
    char member;
};
} // namespace

extern "C" void fn_024c37c4(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_028986c0(object);
    registration.second = &data_10263910;
    registration.first = &data_100c7cc4;
    fn_030ea284(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_024c3978(void*) { return false; }

extern "C" bool fn_024c3980(void*) { return false; }

extern "C" bool fn_024c3988(void* p) { return true; }

extern "C" bool fn_024c3990(void* p) { return false; }

extern "C" bool fn_024c3998(void* p) { return false; }

extern "C" bool fn_024c39a0(void*) { return true; }

extern "C" void fn_024c39a8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024c39ac(const void* object) {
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

extern "C" void* fn_024c39b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024c39d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024c39dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024c3ad4(void* p) { return false; }

extern "C" bool fn_024c3adc(void* p) { return false; }

extern "C" bool fn_024c3ae4(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b1bc, data_1048b1c0, data_100c7c78, Pointer,
                            data_1048b1b4, data_1048b1b8, data_100c7c68, Pointer, data_10485ed8,
                            data_10486e88, data_100c7c58, Pointer, data_10485ed0, data_10486d38,
                            data_100c7c48);

extern "C" bool fn_024c3aec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
