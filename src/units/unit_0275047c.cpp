#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0274d594(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0274d7c4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0274d818(void* p) { return true; }

extern "C" bool fn_027504f0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02750640(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0275064c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02750658(void* p) { return false; }

extern "C" bool fn_02750660(void* p) { return false; }

extern "C" bool fn_02750668(void* p) { return true; }

extern "C" bool fn_02750670(void* p) { return false; }

extern "C" bool fn_02750678(void* p) { return false; }

extern "C" bool fn_02750680(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02750828(const void* object) {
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

extern "C" void* fn_02750830(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02750850(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02750858(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cb48, data_1048cb44, data_10123b88, Token,
                            data_10485ed8, data_10486e88, data_10123b78, Token, data_10485ed0,
                            data_10486d38, data_10123b68);

extern "C" bool fn_02750864(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
