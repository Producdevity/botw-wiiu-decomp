#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02858374(void*, const void*);

extern "C" unsigned char data_101475cc[];

extern "C" void* fn_028587bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02858374(storage, a);
    *(const void**)((char*)storage + 12) = data_101475cc;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_028583e0(void* object, unsigned flags);

extern "C" void fn_02858828(void* object, unsigned flags) {
    teardown::destroy<fn_028583e0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02858520(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101475a8;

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

extern "C" void fn_0285888c(void* object) {
    Registration registration;

    fn_02858520(object);
    registration.second = &data_10263910;
    registration.first = &data_101475a8;
    fn_030e9b44(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104e98f4;

extern "C" float data_104e98f8;

extern "C" float data_104e98fc;

extern "C" unsigned data_104e9900;

extern "C" const float data_101475c4;

extern "C" const float data_101475c8;

extern "C" void fn_02858904() {
    data_104e98f4 = 0;
    data_104e98f8 = data_101475c4;
    data_104e98fc = data_101475c8;
    data_104e9900 = 0x8004efu;
}

extern "C" bool fn_02858944(void*) { return false; }

extern "C" bool fn_0285894c(void*) { return false; }

extern "C" bool fn_02858954(void* p) { return true; }

extern "C" bool fn_0285895c(void* p) { return false; }

extern "C" bool fn_02858964(void* p) { return false; }

extern "C" bool fn_0285896c(void*) { return true; }

extern "C" void fn_02858974(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02858984(const void* object) {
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

extern "C" void* fn_0285898c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028589ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028589b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d6f8, data_1048d6fc, data_10147598, Pointer,
                            data_1048d6f0, data_1048d6f4, data_10147588, Pointer, data_10485ed8,
                            data_10486e88, data_10147578, Pointer, data_10485ed0, data_10486d38,
                            data_10147568);

extern "C" bool fn_02858aa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
