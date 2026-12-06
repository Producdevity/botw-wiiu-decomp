#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026d325c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026d32b0(void* p) { return true; }

extern "C" bool fn_026d3e7c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_026d3fcc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026d3fd8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026d3fe4(void* p) { return false; }

extern "C" bool fn_026d3fec(void* p) { return false; }

extern "C" bool fn_026d3ff4(void* p) { return true; }

extern "C" bool fn_026d3ffc(void* p) { return false; }

extern "C" bool fn_026d4004(void* p) { return false; }

extern "C" bool fn_026d400c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026d41b4(const void* object) {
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

extern "C" void* fn_026d41bc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026d41dc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026d41e4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c6e0, data_1048c6dc, data_10113c18, Token,
                            data_10485ed8, data_10486e88, data_10113c08, Token, data_10485ed0,
                            data_10486d38, data_10113bf8);

extern "C" bool fn_026d41f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
