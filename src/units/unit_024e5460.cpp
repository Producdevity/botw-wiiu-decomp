#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_024e51ec(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_024e5228(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02898410(void*, const void*);

extern "C" unsigned char data_100cc8a0[];

extern "C" void* fn_024e5264(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02898410(storage, a);
    *(const void**)((char*)storage + 12) = data_100cc8a0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024e52d0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024e5324(void*, void*) { return true; }

typedef int s32;

extern "C" void fn_028986c0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100cc88c;

namespace {
struct Object {
    char padding_2C[0x2C];
    char member;
};
} // namespace

extern "C" void fn_024e540c(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_028986c0(object);
    registration.second = &data_10263910;
    registration.first = &data_100cc88c;
    fn_030e9b44(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_024e54b4(void*) { return false; }

extern "C" bool fn_024e54bc(void*) { return false; }

extern "C" bool fn_024e54c4(void* p) { return true; }

extern "C" bool fn_024e54cc(void* p) { return false; }

extern "C" bool fn_024e54d4(void* p) { return false; }

extern "C" bool fn_024e54dc(void*) { return true; }

extern "C" void fn_024e54e4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_024e54e8(const void* object) {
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

extern "C" void* fn_024e54f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024e5510(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024e5518(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_024e5610(void* p) { return false; }

extern "C" bool fn_024e5618(void* p) { return false; }

extern "C" bool fn_024e5620(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b3a8, data_1048b3ac, data_100cc874, Pointer,
                            data_1048b1b4, data_1048b1b8, data_100cc864, Pointer, data_10485ed8,
                            data_10486e88, data_100cc854, Pointer, data_10485ed0, data_10486d38,
                            data_100cc844);

extern "C" bool fn_024e5628(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
