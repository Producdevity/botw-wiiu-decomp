#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025d7af0(void*, const void*);

extern "C" unsigned char data_1010a954[];

extern "C" void* fn_0268eeb8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(164);
        if (!storage)
            return storage;
    }
    fn_025d7af0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1010a954;
    return storage;
}

extern "C" bool fn_0268f6b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0268f6bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0268f6c8(void*) { return false; }

extern "C" bool fn_0268f6d0(void*) { return false; }

extern "C" bool fn_0268f6d8(void* p) { return true; }

extern "C" bool fn_0268f6e0(void* p) { return false; }

extern "C" bool fn_0268f6e8(void* p) { return false; }

extern "C" bool fn_0268f6f0(void*) { return true; }

extern "C" void fn_0268f6f8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0268f708(const void* object) {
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

extern "C" void* fn_0268f710(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0268f730(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0268f738(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0268f744(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c434, data_1048c438, data_1010a890, Pointer,
                            data_1048b3d8, data_1048b3dc, data_1010a880, Pointer, data_10485ed8,
                            data_10486e88, data_1010a870, Pointer, data_10485ed0, data_10486d38,
                            data_1010a860);

extern "C" bool fn_0268f7a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
