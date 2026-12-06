#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02765c48(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_025c21d0(void* object, unsigned flags);

extern "C" void fn_02765cf8(void* object, unsigned flags) {
    teardown::destroy<fn_025c21d0, 0, 0>(object, flags);
}

extern "C" bool fn_02766f9c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02767110(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_0276711c(void*) { return false; }

extern "C" bool fn_02767124(void*) { return false; }

extern "C" bool fn_0276712c(void* p) { return true; }

extern "C" bool fn_02767134(void* p) { return false; }

extern "C" bool fn_0276713c(void*) { return true; }

extern "C" void fn_02767144(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027672a0(const void* object) {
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

extern "C" void* fn_027672a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027672c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027672d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027672dc(void* p) { return true; }

extern "C" int fn_027672e4(void* p) { return 9; }

extern "C" bool fn_027672ec(void* p) { return false; }

extern "C" bool fn_027672f8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cc6c, data_1048cc68, data_10127f64, Pointer,
                            data_1048b490, data_1048b494, data_10127f44, Pointer, data_10485ed8,
                            data_10486e88, data_10127f34, Pointer, data_10485ed0, data_10486d38,
                            data_10127f24);

extern "C" bool fn_02767300(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
