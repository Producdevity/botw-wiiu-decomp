#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026828c0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_026828fc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_02682938(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028a1e9c(void*, const void*);

extern "C" unsigned char data_10108a68[];

extern "C" void* fn_02682974(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    fn_028a1e9c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10108a68;
    return storage;
}

extern "C" void fn_028a1f14(void* object, unsigned flags);

extern "C" void fn_026829d8(void* object, unsigned flags) {
    teardown::destroy<fn_028a1f14, 0, 0>(object, flags);
}

extern "C" unsigned data_104dc25c;

extern "C" float data_104dc260;

extern "C" float data_104dc264;

extern "C" unsigned data_104dc268;

extern "C" const float data_10108a60;

extern "C" const float data_10108a64;

extern "C" void fn_02682b68() {
    data_104dc25c = 0;
    data_104dc260 = data_10108a60;
    data_104dc264 = data_10108a64;
    data_104dc268 = 0x8004efu;
}

extern "C" bool fn_02682ba8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02682bb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02682bc0(void*) { return false; }

extern "C" bool fn_02682bc8(void*) { return false; }

extern "C" bool fn_02682bd0(void* p) { return true; }

extern "C" bool fn_02682bd8(void* p) { return false; }

extern "C" bool fn_02682be0(void* p) { return false; }

extern "C" bool fn_02682be8(void*) { return true; }

extern "C" void fn_02682bf0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02682c00(const void* object) {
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

extern "C" void* fn_02682c08(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02682c28(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02682c30(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c464, data_1048c468, data_10108a2c, Pointer,
                            data_1048b590, data_1048b594, data_10108a1c, Pointer, data_10485ed8,
                            data_10486e88, data_10108a0c, Pointer, data_10485ed0, data_10486d38,
                            data_101089fc);

extern "C" bool fn_02682c3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
