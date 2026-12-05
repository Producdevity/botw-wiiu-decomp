#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02788988(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_027889c4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_02788a00(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" int data_1012cc3c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02787bb0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02788a3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02787bb0(storage, a);
    *(const void**)((char*)storage + 12) = &data_1012cc3c;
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

extern "C" void fn_02787c3c(void* object, unsigned flags);

extern "C" void fn_02788ad0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02787c3c, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02787fa4(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1012cc18;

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

extern "C" void fn_02788b34(void* object) {
    Registration registration;

    fn_02787fa4(object);
    registration.second = &data_10263910;
    registration.first = &data_1012cc18;
    fn_030e9aa8(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02789008(void* p) { return false; }

extern "C" bool fn_02789010(void* p) { return false; }

extern "C" bool fn_02789018(void* p) { return true; }

extern "C" bool fn_02789020(void* p) { return false; }

extern "C" bool fn_02789028(void* p) { return false; }

extern "C" bool fn_02789030(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02789048(const void* object) {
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

extern "C" void* fn_02789050(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02789070(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02789078(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0278914c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cde8, data_1048cdec, data_1012cbc8, Pointer,
                            data_1048cba8, data_1048cbac, data_1012cbb8, Pointer, data_10485ed8,
                            data_10486e88, data_1012cba8, Pointer, data_10485ed0, data_10486d38,
                            data_1012cb98);

extern "C" bool fn_0278915c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
