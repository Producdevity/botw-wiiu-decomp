#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0291e4c0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0291eae4(void*, const void*);

extern "C" unsigned char data_10165784[];

extern "C" void* fn_0291e560(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0291eae4(storage, arg);
    *(const void**)((char*)storage + 12) = data_10165784;
    return storage;
}

extern "C" void fn_0291eb48(void* object, unsigned flags);

extern "C" void fn_0291e5c4(void* object, unsigned flags) {
    teardown::destroy<fn_0291eb48, 0, 0>(object, flags);
}

extern "C" bool fn_0291e8a8(void*) { return false; }

extern "C" bool fn_0291e8b0(void*) { return false; }

extern "C" bool fn_0291e8b8(void* p) { return true; }

extern "C" bool fn_0291e8c0(void*, void*) { return true; }

extern "C" void fn_0291e8c8(void*) {}

extern "C" bool fn_0291e8d0(void* p) { return false; }

extern "C" bool fn_0291e8d8(void* p) { return false; }

extern "C" bool fn_0291e8e0(void*) { return true; }

extern "C" void fn_0291e8e8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0291e8f8(const void* object) {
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

extern "C" void* fn_0291e900(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291e920(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0291e928(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0291e934(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0291e970(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0291e9ac(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048de78, data_1048de74, data_10165758, Pointer,
                            data_1048de70, data_1048de6c, data_10165748, Pointer, data_10485ed8,
                            data_10486e88, data_10165738, Pointer, data_10485ed0, data_10486d38,
                            data_10165728);

extern "C" bool fn_0291e9e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
