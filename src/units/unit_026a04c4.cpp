#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0269fa64(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0269faa0(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0269fadc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0269fc30(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_026a02c8(void* context);

extern "C" void fn_0295fd2c(void* context);

extern "C" void fn_026a0490(void* context) {
    __schedule_barrier();
    fn_026a02c8(context);
    fn_0295fd2c(context);
}

extern "C" bool fn_026a0624(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_026a0630(void* p) { return false; }

extern "C" bool fn_026a0638(void* p) { return false; }

extern "C" bool fn_026a0640(void* p) { return true; }

extern "C" bool fn_026a0648(void* p) { return true; }

extern "C" bool fn_026a0650(void* p) { return false; }

extern "C" bool fn_026a0658(void* p) { return false; }

extern "C" bool fn_026a0660(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026a0678(const void* object) {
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

extern "C" void* fn_026a0680(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026a06a0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026a06a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026a06b4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" unsigned fn_026a0798(void* p) { return *(unsigned*)((char*)p + 40); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c504, data_1048c508, data_1010c4d0, Pointer,
                            data_1048c4fc, data_1048c500, data_1010c4c0, Pointer, data_10485ed8,
                            data_10486e88, data_1010c4b0, Pointer, data_10485ed0, data_10486d38,
                            data_1010c4a0);

extern "C" bool fn_026a07a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
