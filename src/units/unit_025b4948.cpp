#include "botw/virtual_child_forwarding.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025b3a88(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_030ea2e0(void* context);

extern "C" void fn_025b3d84(void* context);

extern "C" void fn_025b3d94(void* context) {
    __schedule_barrier();
    fn_030ea2e0(context);
    fn_025b3d84(context);
}

extern "C" void fn_030ea2cc(void* context);

extern "C" void fn_025b3f90(void* context) {
    __schedule_barrier();
    fn_030ea2cc(context);
    fn_025b3d84(context);
}

extern "C" bool fn_025b4b70(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_025b4cc0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025b4ccc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025b4cd8(void* p) { return false; }

extern "C" bool fn_025b4ce0(void* p) { return false; }

extern "C" bool fn_025b4ce8(void* p) { return true; }

extern "C" bool fn_025b4cf0(void* p) { return false; }

extern "C" bool fn_025b4cf8(void* p) { return false; }

extern "C" bool fn_025b4d00(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025b4ea8(const void* object) {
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

extern "C" void* fn_025b4eb0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025b4ed0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025b4ed8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd04, data_1048bd00, data_100ebb00, Token,
                            data_10485ed8, data_10486e88, data_100ebaf0, Token, data_10485ed0,
                            data_10486d38, data_100ebae0);

extern "C" bool fn_025b4ee4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
