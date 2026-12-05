#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02741e14(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025653d4(void*, const void*);

extern "C" unsigned char data_10121fe0[];

extern "C" void* fn_02741eb4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025653d4(storage, a);
    *(const void**)((char*)storage + 12) = data_10121fe0;
    *(unsigned*)((char*)storage + 64) = 0;
    return storage;
}

extern "C" void fn_025654ac(void* object, unsigned flags);

extern "C" void fn_02741f20(void* object, unsigned flags) {
    teardown::destroy<fn_025654ac, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02565bac(void*);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10121fc8;

namespace {
struct Object {
    char padding_40[0x40];
    char member;
};
} // namespace

extern "C" void fn_02741f84(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02565bac(object);
    registration.second = &data_10263910;
    registration.first = &data_10121fc8;
    fn_030ea164(object, &((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104e1ecc;

extern "C" float data_104e1ed0;

extern "C" float data_104e1ed4;

extern "C" unsigned data_104e1ed8;

extern "C" const float data_10121fd8;

extern "C" const float data_10121fdc;

extern "C" void fn_02741fd8() {
    data_104e1ecc = 0;
    data_104e1ed0 = data_10121fd8;
    data_104e1ed4 = data_10121fdc;
    data_104e1ed8 = 0x8004efu;
}

extern "C" bool fn_02742018(void*) { return false; }

extern "C" bool fn_02742020(void*) { return false; }

extern "C" bool fn_02742028(void* p) { return true; }

extern "C" bool fn_02742030(void* p) { return false; }

extern "C" bool fn_02742038(void* p) { return false; }

extern "C" bool fn_02742040(void*) { return true; }

extern "C" void fn_02742048(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02742058(const void* object) {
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

extern "C" void* fn_02742060(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02742080(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02742088(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02742094(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_027420d0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cadc, data_1048cae0, data_10121fb8, Pointer,
                            data_1048ba50, data_1048ba54, data_10121fa8, Pointer, data_10485ed8,
                            data_10486e88, data_10121f98, Pointer, data_10485ed0, data_10486d38,
                            data_10121f88);

extern "C" bool fn_02742170(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
