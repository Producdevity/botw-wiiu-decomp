#include "botw/lookup_scalar.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"

extern "C" void fn_025daec8(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025db3f4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_025db420(void* owner, const unsigned* input, const void* key) {
    return lookup_copy::store_scalar<1>(owner, input, key);
}

extern "C" bool fn_025db474(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025db5e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025db5f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025db600(void* p) { return false; }

extern "C" bool fn_025db608(void* p) { return false; }

extern "C" bool fn_025db610(void* p) { return true; }

extern "C" bool fn_025db618(void* p) { return false; }

extern "C" bool fn_025db620(void* p) { return false; }

extern "C" bool fn_025db628(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_025db8d8(const void* object) {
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

extern "C" void* fn_025db8e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025db900(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025db908(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3_IS(Chain, Pointer, data_104877e8, data_104877e4, data_100efc98, Pointer,
                               data_104877e0, data_104877dc, data_100efca8, Pointer, data_10485ecc,
                               data_10487120, data_100efc68);

extern "C" bool fn_025db98c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_025dba48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_025dbc60(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_025dbc9c(void* p) { return *(unsigned*)(*(char**)((char*)p + 40) + 0); }
