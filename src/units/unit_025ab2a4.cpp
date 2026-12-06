#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025a9f18(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025aa138(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_025aa18c(void* p) { return true; }

extern "C" bool fn_025ab2f8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025ab46c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025ab478(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025ab484(void* p) { return false; }

extern "C" bool fn_025ab48c(void* p) { return false; }

extern "C" bool fn_025ab494(void* p) { return true; }

extern "C" bool fn_025ab49c(void* p) { return false; }

extern "C" bool fn_025ab4a4(void* p) { return false; }

extern "C" bool fn_025ab4ac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025ab610(const void* object) {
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

extern "C" void* fn_025ab618(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025ab638(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025ab640(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bcc4, data_1048bcc0, data_100eaaa0, Token,
                            data_10485ed8, data_10486e88, data_100eaa90, Token, data_10485ed0,
                            data_10486d38, data_100eaa80);

extern "C" bool fn_025ab64c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
