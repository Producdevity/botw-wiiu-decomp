#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_025ab7b4(void* p) { return true; }

typedef int s32;

extern "C" void fn_02950880(int);

struct StatefulEntry;

extern "C" StatefulEntry* fn_0378af4c(void*);

extern "C" void fn_0378b19c(void*, void*);

extern "C" void fn_025ac44c(void** object) {
    if (fn_0378af4c(*object) != 0) {
        fn_0378b19c(*object, 0);
    }
    fn_02950880((s32)*object);
}

extern "C" bool fn_025ac6dc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_025ac720(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025ac894(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025ac8a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025ac8ac(void* p) { return false; }

extern "C" bool fn_025ac8b4(void* p) { return false; }

extern "C" bool fn_025ac8bc(void* p) { return true; }

extern "C" bool fn_025ac8c4(void* p) { return false; }

extern "C" bool fn_025ac8cc(void* p) { return false; }

extern "C" bool fn_025ac8d4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025acbc8(const void* object) {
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

extern "C" void* fn_025acbd0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025acbf0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025acbf8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bcc8, data_1048bccc, data_100ead48, Token,
                            data_10485ed8, data_10486e88, data_100ead38, Token, data_10485ed0,
                            data_10486d38, data_100ead28);

extern "C" bool fn_025acc04(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
