#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027ebdf4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_027ebe30(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" int data_10137d28;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02898410(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_027ebe6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02898410(storage, a);
    *(const void**)((char*)storage + 12) = &data_10137d28;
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

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027ebf00(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_027ebf54(void* p) { return true; }

typedef int s32;

extern "C" void fn_028986c0(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10137d14;

namespace {
struct Object {
    unsigned char padding_0[0x2C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_027ebf68(void* object) {
    Registration registration;

    fn_028986c0(object);
    registration.second = &data_10263910;
    registration.first = &data_10137d14;
    fn_030e9aa8(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104e63c0;

extern "C" float data_104e63c4;

extern "C" float data_104e63c8;

extern "C" unsigned data_104e63cc;

extern "C" const float data_10137d20;

extern "C" const float data_10137d24;

extern "C" void fn_027ec0a0() {
    data_104e63c0 = 0;
    data_104e63c4 = data_10137d20;
    data_104e63c8 = data_10137d24;
    data_104e63cc = 0x8004efu;
}

extern "C" bool fn_027ec0e0(void* p) { return false; }

extern "C" bool fn_027ec0e8(void* p) { return false; }

extern "C" bool fn_027ec0f0(void* p) { return true; }

extern "C" bool fn_027ec0f8(void* p) { return false; }

extern "C" bool fn_027ec100(void* p) { return false; }

extern "C" bool fn_027ec108(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027ec114(const void* object) {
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

extern "C" void* fn_027ec11c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027ec13c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027ec144(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027ec23c(void* p) { return false; }

extern "C" bool fn_027ec244(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d078, data_1048d07c, data_10137d04, Pointer,
                            data_1048b1b4, data_1048b1b8, data_10137cf4, Pointer, data_10485ed8,
                            data_10486e88, data_10137ce4, Pointer, data_10485ed0, data_10486d38,
                            data_10137cd4);

extern "C" bool fn_027ec24c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
