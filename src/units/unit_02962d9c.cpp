#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0295f56c(void*, const void*);

extern "C" unsigned char data_1016ea50[];

extern "C" void* fn_02962bfc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0295f56c(storage, a);
    *(const void**)((char*)storage + 12) = data_1016ea50;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02962c68(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02962cbc(void*, void*) { return true; }

typedef int s32;

extern "C" void fn_0295f99c(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1016ea38;

namespace {
struct Object {
    unsigned char padding_0[0x3C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02962d48(void* object) {
    Registration registration;

    fn_0295f99c(object);
    registration.second = &data_10263910;
    registration.first = &data_1016ea38;
    fn_030e9d18(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02962df0(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02962dfc(void*) { return false; }

extern "C" bool fn_02962e04(void*) { return false; }

extern "C" bool fn_02962e0c(void* p) { return true; }

extern "C" bool fn_02962e14(void* p) { return false; }

extern "C" bool fn_02962e1c(void* p) { return false; }

extern "C" bool fn_02962e24(void*) { return true; }

extern "C" void fn_02962e2c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02962e3c(const void* object) {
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

extern "C" void* fn_02962e44(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02962e64(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02962e6c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02962e78(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_02962f5c(void* p) { return *(unsigned*)((char*)p + 40); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e170, data_1048e174, data_1016ea28, Pointer,
                            data_1048c4fc, data_1048c500, data_1016ea18, Pointer, data_10485ed8,
                            data_10486e88, data_1016ea08, Pointer, data_10485ed0, data_10486d38,
                            data_1016e9f8);

extern "C" bool fn_02962f68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
