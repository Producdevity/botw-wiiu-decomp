#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0285ded4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0285df10(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_02861438(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02861444(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02861450(void* p) { return false; }

extern "C" bool fn_02861458(void* p) { return false; }

extern "C" bool fn_02861460(void* p) { return true; }

extern "C" bool fn_02861468(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02861480(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02861488(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028614a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028614b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028615bc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d754, data_1048d750, data_1014848c, Pointer,
                            data_10486e8c, data_10486e90, data_10148414, Pointer, data_10485ed8,
                            data_10486e88, data_10148404, Pointer, data_10485ed0, data_10486d38,
                            data_101483f4);

extern "C" bool fn_028615c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
