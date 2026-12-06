#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025b616c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_025b7520(void* p) { return true; }

extern "C" bool fn_025b7528(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025b7534(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025b7540(void* p) { return false; }

extern "C" bool fn_025b7548(void* p) { return false; }

extern "C" bool fn_025b7550(void* p) { return true; }

extern "C" bool fn_025b7558(void* p) { return false; }

extern "C" bool fn_025b7560(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025b7578(const void* object) {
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

extern "C" void* fn_025b7580(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025b75a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025b75a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bd20, data_1048bd24, data_100ec088, Pointer,
                            data_1048bd18, data_1048bd1c, data_100ec040, Pointer, data_10485ed8,
                            data_10486e88, data_100ec030, Pointer, data_10485ed0, data_10486d38,
                            data_100ec020);

extern "C" bool fn_025b75b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
