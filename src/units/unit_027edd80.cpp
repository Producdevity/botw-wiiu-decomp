#include "botw/virtual_child_forwarding.h"
#include "botw/descriptor_predicate.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027ed3f4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_027ed430(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_027ed46c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_027ed638(void* p) { return true; }

extern "C" char data_1013832c[];

extern "C" char data_10263910[];

extern "C" bool fn_027edcd0(void* receiver) {
    descriptor_predicate::Descriptor descriptor;
    __schedule_barrier();
    descriptor.dispatch = data_10263910;
    descriptor.payload = data_1013832c;
    return fn_037b82e8(receiver, &descriptor);
}

extern "C" bool fn_027ee0b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027ee0c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027ee0cc(void* p) { return false; }

extern "C" bool fn_027ee0d4(void* p) { return false; }

extern "C" bool fn_027ee0dc(void* p) { return true; }

extern "C" bool fn_027ee0e4(void* p) { return false; }

extern "C" bool fn_027ee0ec(void* p) { return false; }

extern "C" bool fn_027ee0f4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027ee10c(const void* object) {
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

extern "C" void* fn_027ee114(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027ee134(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027ee13c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_027ee148(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d09c, data_1048d098, data_1013825c, Token,
                            data_10485ed8, data_10486e88, data_1013824c, Token, data_10485ed0,
                            data_10486d38, data_1013823c);

extern "C" bool fn_027ee150(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
