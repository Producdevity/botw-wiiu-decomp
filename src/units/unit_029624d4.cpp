#include "botw/teardown.h"
#include "botw/lookup_scalar.h"
#include "botw/lookup_copy.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02961024(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02961078(void* p) { return true; }

extern "C" bool fn_02962528(void* owner, const unsigned* input, const void* key) {
    return lookup_copy::store_scalar<1>(owner, input, key);
}

extern "C" bool fn_0296257c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_029626f0(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_029626fc(void* p) { return false; }

extern "C" bool fn_02962704(void* p) { return false; }

extern "C" bool fn_0296270c(void* p) { return true; }

extern "C" bool fn_02962714(void* p) { return false; }

extern "C" bool fn_0296271c(void* p) { return false; }

extern "C" bool fn_02962724(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029629d4(const void* object) {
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

extern "C" void* fn_029629dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029629fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02962a04(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02962a10(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_02962af4(void* p) { return *(unsigned*)((char*)p + 40); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048e16c, data_1048e168, data_1016e7a8, Pointer,
                            data_1048c4fc, data_1048c500, data_1016e798, Pointer, data_10485ed8,
                            data_10486e88, data_1016e788, Pointer, data_10485ed0, data_10486d38,
                            data_1016e778);

extern "C" bool fn_02962b00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
