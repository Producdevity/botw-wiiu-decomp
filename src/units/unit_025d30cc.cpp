#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025d176c(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x50);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x34);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_025d18dc(void* p) { return true; }

extern "C" bool fn_025d3120(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025d3294(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025d32a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025d32ac(void* p) { return false; }

extern "C" bool fn_025d32b4(void* p) { return false; }

extern "C" bool fn_025d32bc(void* p) { return true; }

extern "C" bool fn_025d32c4(void* p) { return false; }

extern "C" bool fn_025d32cc(void* p) { return false; }

extern "C" bool fn_025d32d4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025d3438(const void* object) {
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

extern "C" void* fn_025d3440(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025d3460(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d3468(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bd84, data_1048bd88, data_100eef50, Token,
                            data_10485ed8, data_10486e88, data_100eef40, Token, data_10485ed0,
                            data_10486d38, data_100eef30);

extern "C" bool fn_025d3474(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
