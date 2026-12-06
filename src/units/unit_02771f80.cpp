#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026c0abc(void* object, unsigned flags);

extern "C" void fn_0276f818(void* object, unsigned flags) {
    teardown::destroy<fn_026c0abc, 0, 0>(object, flags);
}

extern "C" bool fn_02772a9c(void* p) { return false; }

extern "C" bool fn_02772aa4(void* p) { return false; }

extern "C" bool fn_02772aac(void* p) { return true; }

extern "C" bool fn_02772ab4(void* p) { return false; }

extern "C" bool fn_02772abc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02772ad4(const void* object) {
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

extern "C" void* fn_02772adc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02772afc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02772b04(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02772b10(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ccdc, data_1048cce0, data_10129a80, Pointer,
                            data_1048c5ec, data_1048c5f0, data_10129a70, Pointer, data_10485ed8,
                            data_10486e88, data_10129a60, Pointer, data_10485ed0, data_10486d38,
                            data_10129a50);

extern "C" bool fn_02772bb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
