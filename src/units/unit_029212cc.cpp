#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02920ef8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_02920f34(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02920f70(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02921fe0(void*, const void*);

extern "C" unsigned char data_101660a0[];

extern "C" void* fn_02920fac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02921fe0(storage, a);
    *(const void**)((char*)storage + 12) = data_101660a0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_0292204c(void* object, unsigned flags);

extern "C" void fn_02921018(void* object, unsigned flags) {
    teardown::destroy<fn_0292204c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02922440(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1016608c;

namespace {
struct Object {
    unsigned char unknown_0[0x24];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0292107c(void* object) {
    Registration registration;

    fn_02922440(object);
    registration.second = &data_10263910;
    registration.first = &data_1016608c;
    fn_030e9be0(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02921320(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0292132c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02921338(void* p) { return false; }

extern "C" bool fn_02921340(void* p) { return false; }

extern "C" bool fn_02921348(void* p) { return true; }

extern "C" bool fn_02921350(void* p) { return false; }

extern "C" bool fn_02921358(void* p) { return false; }

extern "C" bool fn_02921360(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02921378(const void* object) {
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

extern "C" void* fn_02921380(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029213a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029213a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b4e8, data_1048b4ec, data_1016606c, Pointer,
                            data_1048b4e0, data_1048b4e4, data_1016605c, Pointer, data_10485ed8,
                            data_10486e88, data_1016604c, Pointer, data_10485ed0, data_10486d38,
                            data_1016603c);

extern "C" bool fn_029213b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
