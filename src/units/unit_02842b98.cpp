#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02841bfc(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02841c50(void* p) { return true; }

extern "C" void fn_02c19c50(void*, void*);

extern "C" void fn_028424b8(void* object, void* arg1) { fn_02c19c50(*(void**)object, arg1); }

extern "C" bool fn_02842bec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02842c30(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02842da4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02842db0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02842dbc(void* p) { return false; }

extern "C" bool fn_02842dc4(void* p) { return false; }

extern "C" bool fn_02842dcc(void* p) { return true; }

extern "C" bool fn_02842dd4(void* p) { return false; }

extern "C" bool fn_02842ddc(void* p) { return false; }

extern "C" bool fn_02842de4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028430d8(const void* object) {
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

extern "C" void* fn_028430e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02843100(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02843108(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d5cc, data_1048d5c8, data_10143938, Token,
                            data_10485ed8, data_10486e88, data_10143928, Token, data_10485ed0,
                            data_10486d38, data_10143918);

extern "C" bool fn_02843114(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
