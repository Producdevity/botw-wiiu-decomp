#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0291f040(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0291f07c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_0291f0b8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0291f184(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0291f1d8(void* p) { return true; }

extern "C" unsigned data_104f16fc;

extern "C" float data_104f1700;

extern "C" float data_104f1704;

extern "C" unsigned data_104f1708;

extern "C" const float data_10165adc;

extern "C" const float data_10165ae0;

extern "C" void fn_0291f978() {
    data_104f16fc = 0;
    data_104f1700 = data_10165adc;
    data_104f1704 = data_10165ae0;
    data_104f1708 = 0x8004efu;
}

extern "C" bool fn_0291f9b8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0291f9fc(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0291fb70(void* p) { return false; }

extern "C" bool fn_0291fb78(void* p) { return false; }

extern "C" bool fn_0291fb80(void* p) { return true; }

extern "C" bool fn_0291fb88(void* p) { return false; }

extern "C" bool fn_0291fb90(void* p) { return false; }

extern "C" bool fn_0291fb98(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0291fe8c(const void* object) {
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

extern "C" void* fn_0291fe94(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291feb4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0291febc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048de1c, data_1048de20, data_10165a28, Token,
                            data_10485ed8, data_10486e88, data_10165a18, Token, data_10485ed0,
                            data_10486d38, data_10165a08);

extern "C" bool fn_0291fec8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
