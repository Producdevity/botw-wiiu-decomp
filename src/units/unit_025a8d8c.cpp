#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02596418(void*, const void*);

extern "C" unsigned char data_100ea790[];

extern "C" void* fn_025a86c0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02596418(storage, a);
    *(const void**)((char*)storage + 12) = data_100ea790;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025a872c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_025964c4(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100ea750;

namespace {
struct Object {
    char padding_4C[0x4C];
    char member;
};
} // namespace

extern "C" void fn_025a8b90(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_025964c4(object);
    registration.second = &data_10263910;
    registration.first = &data_100ea750;
    fn_030e9d18(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_025a90c0(void*) { return false; }

extern "C" bool fn_025a90c8(void*) { return false; }

extern "C" bool fn_025a90d0(void* p) { return true; }

extern "C" bool fn_025a90d8(void*, void*) { return true; }

extern "C" bool fn_025a90e0(void* p) { return false; }

extern "C" bool fn_025a90e8(void* p) { return false; }

extern "C" bool fn_025a90f0(void*) { return true; }

extern "C" void fn_025a90f8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025a9108(const void* object) {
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

extern "C" void* fn_025a9110(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025a9130(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025a9138(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025a9144(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025a9180(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_025a9188(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bcb0, data_1048bcb4, data_100ea6c4, Pointer,
                            data_1048b288, data_1048b284, data_100ea6a4, Pointer, data_10485ed8,
                            data_10486e88, data_100ea694, Pointer, data_10485ed0, data_10486d38,
                            data_100ea684);

extern "C" bool fn_025a91c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
