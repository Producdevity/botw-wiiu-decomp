#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0260adac(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0260ade8(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0260afec(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_03485c18(const void*);

extern "C" void fn_03485f68(void*);

struct InferredObject;

extern "C" unsigned int fn_03486c10(const void*);

namespace {
struct Object {
    char unknown_0[0x88];
    InferredObject* target;
};
} // namespace

extern "C" void fn_0260c56c(void* object) {
    if (fn_03485c18(((Object*)object)->target) || fn_03486c10(((Object*)object)->target) != 0) {
        fn_03485f68(((Object*)object)->target);
    }
}

extern "C" unsigned data_104d6718;

extern "C" float data_104d671c;

extern "C" float data_104d6720;

extern "C" unsigned data_104d6724;

extern "C" const float data_100f6588;

extern "C" const float data_100f646c;

extern "C" void fn_0260c8c4() {
    data_104d6718 = 0;
    data_104d671c = data_100f6588;
    data_104d6720 = data_100f646c;
    data_104d6724 = 0x8004efu;
}

extern "C" bool fn_0260c904(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0260c948(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0260c98c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0260cb00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0260cb0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0260cb18(void* p) { return false; }

extern "C" bool fn_0260cb20(void* p) { return false; }

extern "C" bool fn_0260cb28(void* p) { return true; }

extern "C" bool fn_0260cb30(void* p) { return false; }

extern "C" bool fn_0260cb38(void* p) { return false; }

extern "C" bool fn_0260cb40(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0260cfc4(const void* object) {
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

extern "C" void* fn_0260cfcc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0260cfec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0260cff4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bf6c, data_1048bf70, data_100f6438, Token,
                            data_10485ed8, data_10486e88, data_100f6428, Token, data_10485ed0,
                            data_10486d38, data_100f6418);

extern "C" bool fn_0260d000(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
