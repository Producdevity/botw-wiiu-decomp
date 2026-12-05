#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02919844(void*, const void*);

extern "C" unsigned char data_1016637c[];

extern "C" void* fn_0292189c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_02919844(storage, arg);
    *(const void**)((char*)storage + 12) = data_1016637c;
    return storage;
}

extern "C" void fn_029198b0(void* object, unsigned flags);

extern "C" void fn_02921900(void* object, unsigned flags) {
    teardown::destroy<fn_029198b0, 0, 0>(object, flags);
}

extern "C" unsigned data_104f176c;

extern "C" float data_104f1770;

extern "C" float data_104f1774;

extern "C" unsigned data_104f1778;

extern "C" const float data_10166374;

extern "C" const float data_10166378;

extern "C" void fn_02921970() {
    data_104f176c = 0;
    data_104f1770 = data_10166374;
    data_104f1774 = data_10166378;
    data_104f1778 = 0x8004efu;
}

extern "C" bool fn_029219b0(void*) { return false; }

extern "C" bool fn_029219b8(void*) { return false; }

extern "C" bool fn_029219c0(void* p) { return true; }

extern "C" bool fn_029219c8(void* p) { return false; }

extern "C" bool fn_029219d0(void* p) { return false; }

extern "C" bool fn_029219d8(void*) { return true; }

extern "C" void fn_029219e0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_029219f0(const void* object) {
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

extern "C" void* fn_029219f8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02921a18(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02921a20(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02921a2c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02921a68(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048de9c, data_1048dea0, data_10166364, Pointer,
                            data_1048cf60, data_1048cf5c, data_10166354, Pointer, data_10485ed8,
                            data_10486e88, data_10166344, Pointer, data_10485ed0, data_10486d38,
                            data_10166334);

extern "C" bool fn_02921aa4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
