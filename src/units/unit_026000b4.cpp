#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_025ffa34(void* object) { return (*(unsigned char*)((char*)object + 11)) & 1; }

extern "C" bool fn_025ffaa4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_02600a98(void* object, unsigned flags);

extern "C" void fn_025ffb68(void* object, unsigned flags) {
    teardown::destroy<fn_02600a98, 0, 0>(object, flags);
}

extern "C" bool fn_026002dc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02600450(void* p) { return false; }

extern "C" bool fn_02600458(void* p) { return false; }

extern "C" bool fn_02600460(void* p) { return true; }

extern "C" bool fn_02600468(void* p) { return false; }

extern "C" bool fn_02600470(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026005d4(const void* object) {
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

extern "C" void* fn_026005dc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026005fc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02600604(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026006d8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048becc, data_1048bed0, data_100f4508, Pointer,
                            data_1048bec4, data_1048bec8, data_100f44f8, Pointer, data_10485ed8,
                            data_10486e88, data_100f44e8, Pointer, data_10485ed0, data_10486d38,
                            data_100f44d8);

extern "C" bool fn_02600714(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
