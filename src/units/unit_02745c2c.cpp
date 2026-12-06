#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02744a64(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02744ab8(void* p) { return true; }

extern "C" float fn_02b6bce4(void*, void*);

namespace {
struct Object {
    void* owner;
    char unknown_4[0x1C];
    void** key;
    float* base;
};
} // namespace

extern "C" float fn_02744f20(void* object) {

    return *((Object*)object)->base +
           fn_02b6bce4(((Object*)object)->owner, *((Object*)object)->key);
}

extern "C" bool fn_02745e54(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02745e98(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0274600c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02746018(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02746024(void* p) { return false; }

extern "C" bool fn_0274602c(void* p) { return false; }

extern "C" bool fn_02746034(void* p) { return true; }

extern "C" bool fn_0274603c(void* p) { return false; }

extern "C" bool fn_02746044(void* p) { return false; }

extern "C" bool fn_0274604c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02746340(const void* object) {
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

extern "C" void* fn_02746348(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02746368(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02746370(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cb08, data_1048cb04, data_10122788, Token,
                            data_10485ed8, data_10486e88, data_10122778, Token, data_10485ed0,
                            data_10486d38, data_10122768);

extern "C" bool fn_0274637c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
