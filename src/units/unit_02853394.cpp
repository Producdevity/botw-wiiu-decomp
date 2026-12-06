#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02852e14(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02852e68(void* p) { return true; }

extern "C" unsigned data_104e9844;

extern "C" float data_104e9848;

extern "C" float data_104e984c;

extern "C" unsigned data_104e9850;

extern "C" const float data_10146998;

extern "C" const float data_1014699c;

extern "C" void fn_02853394() {
    data_104e9844 = 0;
    data_104e9848 = data_10146998;
    data_104e984c = data_1014699c;
    data_104e9850 = 0x8004efu;
}

extern "C" bool fn_028533d4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02853418(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0285358c(void* p) { return false; }

extern "C" bool fn_02853594(void* p) { return false; }

extern "C" bool fn_0285359c(void* p) { return true; }

extern "C" bool fn_028535a4(void* p) { return false; }

extern "C" bool fn_028535ac(void* p) { return false; }

extern "C" bool fn_028535b4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028538a8(const void* object) {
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

extern "C" void* fn_028538b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028538d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028538d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d6bc, data_1048d6b8, data_10146918, Token,
                            data_10485ed8, data_10486e88, data_10146908, Token, data_10485ed0,
                            data_10486d38, data_101468f8);

extern "C" bool fn_028538e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
