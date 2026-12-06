#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_029754fc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02975538(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02975660(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_029756b4(void* p) { return true; }

extern "C" unsigned data_104f4288;

extern "C" float data_104f428c;

extern "C" float data_104f4290;

extern "C" unsigned data_104f4294;

extern "C" const float data_101724f0;

extern "C" const float data_101724f4;

extern "C" void fn_029762fc() {
    data_104f4288 = 0;
    data_104f428c = data_101724f0;
    data_104f4290 = data_101724f4;
    data_104f4294 = 0x8004efu;
}

extern "C" bool fn_0297633c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02976380(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_029764f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02976500(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0297650c(void* p) { return false; }

extern "C" bool fn_02976514(void* p) { return false; }

extern "C" bool fn_0297651c(void* p) { return true; }

extern "C" bool fn_02976524(void* p) { return false; }

extern "C" bool fn_0297652c(void* p) { return false; }

extern "C" bool fn_02976534(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02976828(const void* object) {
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

extern "C" void* fn_02976830(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02976850(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02976858(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e2a8, data_1048e2a4, data_101723b8, Token,
                            data_10485ed8, data_10486e88, data_101723a8, Token, data_10485ed0,
                            data_10486d38, data_10172398);

extern "C" bool fn_02976864(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
