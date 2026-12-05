#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027e2e10(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_027e2e4c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0295f56c(void*, const void*);

extern "C" unsigned char data_101357a8[];

extern "C" void* fn_027e2e88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0295f56c(storage, a);
    *(const void**)((char*)storage + 12) = data_101357a8;
    *(unsigned*)((char*)storage + 60) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e2ef4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027e2f48(void*, void*) { return true; }

extern "C" void fn_027e2f58(void*) {}

typedef int s32;

extern "C" void fn_0295f99c(void*);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10135788;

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

extern "C" void fn_027e2f5c(void* object) {
    Registration registration;

    fn_0295f99c(object);
    registration.second = &data_10263910;
    registration.first = &data_10135788;
    fn_030ea0cc(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_027e32a4(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_027e32b0(void*) { return false; }

extern "C" bool fn_027e32b8(void*) { return false; }

extern "C" bool fn_027e32c0(void* p) { return true; }

extern "C" bool fn_027e32c8(void* p) { return false; }

extern "C" bool fn_027e32d0(void* p) { return false; }

extern "C" bool fn_027e32d8(void*) { return true; }

extern "C" void fn_027e32e0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027e32f0(const void* object) {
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

extern "C" void* fn_027e32f8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027e3318(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e3320(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027e332c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_027e3410(void* p) { return *(unsigned*)((char*)p + 40); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cf80, data_1048cf7c, data_10135778, Pointer,
                            data_1048c4fc, data_1048c500, data_10135768, Pointer, data_10485ed8,
                            data_10486e88, data_10135758, Pointer, data_10485ed0, data_10486d38,
                            data_10135748);

extern "C" bool fn_027e341c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
