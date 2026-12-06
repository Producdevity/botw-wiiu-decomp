#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025189c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02518c98(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" float* fn_0294ecd8(int handle);

extern "C" void fn_02519058(void* object) { fn_0294ecd8(*(int*)object); }

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_0294ee18(void*);

extern "C" int fn_02b67054(void*, int);

extern "C" u8 fn_02519464(void** object_slot) {
    s32 result = 1;
    if ((fn_02b67054(*object_slot, 0) == 0) && (fn_0294ee18(*object_slot) != 3)) {
        result = 0;
    }
    return result;
}

extern "C" const float data_100d5618;

extern "C" bool fn_02519818(void* p) { return !(*(float*)((char*)p + 152) > data_100d5618); }

extern "C" bool fn_0251a318(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0251a35c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0251a4d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0251a4dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0251a4e8(void* p) { return false; }

extern "C" bool fn_0251a4f0(void* p) { return false; }

extern "C" bool fn_0251a4f8(void* p) { return true; }

extern "C" bool fn_0251a500(void* p) { return true; }

extern "C" bool fn_0251a508(void* p) { return false; }

extern "C" bool fn_0251a510(void* p) { return false; }

extern "C" bool fn_0251a518(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0251a80c(const void* object) {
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

extern "C" void* fn_0251a814(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0251a834(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0251a83c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b668, data_1048b664, data_100d54a8, Token,
                            data_10485ed8, data_10486e88, data_100d5470, Token, data_10485ed0,
                            data_10486d38, data_100d5460);

extern "C" bool fn_0251a848(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
