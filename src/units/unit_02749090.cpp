#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02748de0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02748e1c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025d15e4(void*, const void*);

extern "C" unsigned char data_101231d0[];

extern "C" void* fn_02748e58(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_025d15e4(storage, arg);
    *(const void**)((char*)storage + 12) = data_101231d0;
    return storage;
}

extern "C" void fn_025d176c(void* object, unsigned flags);

extern "C" void fn_02748ebc(void* object, unsigned flags) {
    teardown::destroy<fn_025d176c, 0, 0>(object, flags);
}

extern "C" bool fn_027490e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027490f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027490fc(void*) { return false; }

extern "C" bool fn_02749104(void*) { return false; }

extern "C" bool fn_0274910c(void* p) { return true; }

extern "C" bool fn_02749114(void* p) { return false; }

extern "C" bool fn_0274911c(void* p) { return false; }

extern "C" bool fn_02749124(void*) { return true; }

extern "C" void fn_0274912c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0274913c(const void* object) {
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

extern "C" void* fn_02749144(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02749164(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0274916c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cb24, data_1048cb28, data_101231b8, Pointer,
                            data_1048bd84, data_1048bd88, data_10123198, Pointer, data_10485ed8,
                            data_10486e88, data_10123188, Pointer, data_10485ed0, data_10486d38,
                            data_10123178);

extern "C" bool fn_02749178(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
