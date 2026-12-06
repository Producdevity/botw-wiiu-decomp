#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028e3b78(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028e3bcc(void* p) { return true; }

extern "C" void fn_028e42e4(void* object) {
    *(int*)((char*)object + 60) = (*(int*)((char*)object + 60)) + 1;
}

extern "C" bool fn_028e4bf4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_028e4c38(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_028e4c7c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_028e4df0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028e4dfc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028e4e08(void* p) { return false; }

extern "C" bool fn_028e4e10(void* p) { return false; }

extern "C" bool fn_028e4e18(void* p) { return true; }

extern "C" bool fn_028e4e20(void* p) { return false; }

extern "C" bool fn_028e4e28(void* p) { return false; }

extern "C" bool fn_028e4e30(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028e52b4(const void* object) {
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

extern "C" void* fn_028e52bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028e52dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028e52e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dba0, data_1048dba4, data_1015b270, Token,
                            data_10485ed8, data_10486e88, data_1015b260, Token, data_10485ed0,
                            data_10486d38, data_1015b250);

extern "C" bool fn_028e52f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
