#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_026d82d0(void*, const void*);

extern "C" unsigned char data_10114a98[];

extern "C" void* fn_026d7ea8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_026d82d0(storage, a);
    *(const void**)((char*)storage + 12) = data_10114a98;
    *(unsigned*)((char*)storage + 48) = 0;
    return storage;
}

extern "C" void fn_026d8360(void* object, unsigned flags);

extern "C" void fn_026d7f14(void* object, unsigned flags) {
    teardown::destroy<fn_026d8360, 0, 0>(object, flags);
}

typedef int s32;

struct InWaterSelect;

extern "C" void fn_026d8584(InWaterSelect*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10114a80;

extern "C" void fn_026d804c(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_026d8584((InWaterSelect*)object);
    name.vtable = &data_10263910;
    name.string = &data_10114a80;
    fn_030ea23c(object, (char*)object + 0x30, &name.string);
}

extern "C" unsigned data_104dea90;

extern "C" float data_104dea94;

extern "C" float data_104dea98;

extern "C" unsigned data_104dea9c;

extern "C" const float data_10114a90;

extern "C" const float data_10114a94;

extern "C" void fn_026d80a0() {
    data_104dea90 = 0;
    data_104dea94 = data_10114a90;
    data_104dea98 = data_10114a94;
    data_104dea9c = 0x8004efu;
}

extern "C" bool fn_026d80e0(void*) { return false; }

extern "C" bool fn_026d80e8(void*) { return false; }

extern "C" bool fn_026d80f0(void* p) { return true; }

extern "C" bool fn_026d80f8(void* p) { return false; }

extern "C" bool fn_026d8100(void* p) { return false; }

extern "C" bool fn_026d8108(void*) { return true; }

extern "C" void fn_026d8110(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026d8120(const void* object) {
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

extern "C" void* fn_026d8128(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d8148(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d8150(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026d815c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_026d8198(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c728, data_1048c72c, data_10114a54, Pointer,
                            data_1048c074, data_1048c078, data_10114a44, Pointer, data_10485ed8,
                            data_10486e88, data_10114a34, Pointer, data_10485ed0, data_10486d38,
                            data_10114a24);

extern "C" bool fn_026d81d4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
