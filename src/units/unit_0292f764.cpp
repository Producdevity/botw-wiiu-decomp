#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0292f21c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0292f270(void* p) { return true; }

namespace {
struct Object {
    unsigned char unknown_0[56];
    unsigned char ready;
};
} // namespace

extern "C" bool fn_02b628fc();

extern "C" void fn_0292f348(void* context) {
    if (fn_02b628fc())
        static_cast<Object*>(context)->ready = 1;
}

extern "C" bool fn_0292f98c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0292f9d0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0292fb44(void* p) { return false; }

extern "C" bool fn_0292fb4c(void* p) { return false; }

extern "C" bool fn_0292fb54(void* p) { return true; }

extern "C" bool fn_0292fb5c(void* p) { return false; }

extern "C" bool fn_0292fb64(void* p) { return false; }

extern "C" bool fn_0292fb6c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0292fe60(const void* object) {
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

extern "C" void* fn_0292fe68(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0292fe88(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0292fe90(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048df7c, data_1048df80, data_10168f24, Token,
                            data_10485ed8, data_10486e88, data_10168f14, Token, data_10485ed0,
                            data_10486d38, data_10168f04);

extern "C" bool fn_0292fe9c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
