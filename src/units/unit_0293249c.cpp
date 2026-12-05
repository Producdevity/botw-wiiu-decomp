#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_101697fc[];

extern "C" void* fn_029322c4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02919844(storage, a);
    *(const void**)((char*)storage + 12) = data_101697fc;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_02932330(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02919b40(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101697e8;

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

extern "C" void fn_02932394(void* object) {
    Registration registration;

    fn_02919b40(object);
    registration.second = &data_10263910;
    registration.first = &data_101697e8;
    fn_030e9be0(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_029324f0(void*) { return false; }

extern "C" bool fn_029324f8(void*) { return false; }

extern "C" bool fn_02932500(void* p) { return true; }

extern "C" bool fn_02932508(void* p) { return false; }

extern "C" bool fn_02932510(void* p) { return false; }

extern "C" bool fn_02932518(void*) { return true; }

extern "C" void fn_02932520(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02932530(const void* object) {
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

extern "C" void* fn_02932538(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02932558(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02932560(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0293256c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_029325a8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dfb0, data_1048dfb4, data_101697d8, Pointer,
                            data_1048cf60, data_1048cf5c, data_101697c8, Pointer, data_10485ed8,
                            data_10486e88, data_101697b8, Pointer, data_10485ed0, data_10486d38,
                            data_101697a8);

extern "C" bool fn_029325e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
