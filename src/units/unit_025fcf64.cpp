#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025fcb54(void*, const void*);

extern "C" unsigned char data_100f3ddc[];

extern "C" void* fn_025fce6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    fn_025fcb54(storage, arg);
    *(const void**)((char*)storage + 12) = data_100f3ddc;
    return storage;
}

extern "C" void fn_025fcbb8(void* object, unsigned flags);

extern "C" void fn_025fced0(void* object, unsigned flags) {
    teardown::destroy<fn_025fcbb8, 0, 0>(object, flags);
}

extern "C" bool fn_025fcfb8(void*) { return false; }

extern "C" bool fn_025fcfc0(void*) { return false; }

extern "C" bool fn_025fcfc8(void* p) { return true; }

extern "C" bool fn_025fcfd0(void* p) { return false; }

extern "C" bool fn_025fcfd8(void* p) { return false; }

extern "C" bool fn_025fcfe0(void*) { return true; }

extern "C" void fn_025fcfe8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025fcff8(const void* object) {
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

extern "C" void* fn_025fd000(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025fd020(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025fd028(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_025fd034(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_025fd070(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048beb4, data_1048beb8, data_100f3dc4, Pointer,
                            data_1048beac, data_1048beb0, data_100f3db4, Pointer, data_1048bea4,
                            data_1048bea8, data_100f3da4, Token, data_10485ed8, data_10486e88,
                            data_100f3d94, Token, data_10485ed0, data_10486d38, data_100f3d84);

extern "C" bool fn_025fd0ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
