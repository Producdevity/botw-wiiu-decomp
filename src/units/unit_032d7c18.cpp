#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032d74f4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_032d7548(void* p) { return true; }

extern "C" unsigned data_1054d448;

extern "C" float data_1054d44c;

extern "C" float data_1054d450;

extern "C" unsigned data_1054d454;

extern "C" const float data_102a9fb8;

extern "C" const float data_102a9fbc;

extern "C" void fn_032d7c18() {
    data_1054d448 = 0;
    data_1054d44c = data_102a9fb8;
    data_1054d450 = data_102a9fbc;
    data_1054d454 = 0x8004efu;
}

extern "C" bool fn_032d7c58(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_032d7da8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d7db4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d7dc0(void* p) { return false; }

extern "C" bool fn_032d7dc8(void* p) { return false; }

extern "C" bool fn_032d7dd0(void* p) { return true; }

extern "C" bool fn_032d7dd8(void* p) { return false; }

extern "C" bool fn_032d7de0(void* p) { return false; }

extern "C" bool fn_032d7de8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_032d7f90(const void* object) {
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

extern "C" void* fn_032d7f98(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032d7fb8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032d7fc0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901bc, data_10492d24, data_102a9f18, Token,
                            data_10485ed8, data_10486e88, data_102a9f08, Token, data_10485ed0,
                            data_10486d38, data_102a9ef8);

extern "C" bool fn_032d7fcc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
