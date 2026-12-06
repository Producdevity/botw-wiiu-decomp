#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct ProcLink;

extern "C" void fn_0378c734(ProcLink* link);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0252dfa4(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x54;
        fn_0378da14(handle);
        fn_0378c734(reinterpret_cast<ProcLink*>(bytes + 0x4c));
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0252e008(void* p) { return true; }

extern "C" bool fn_0252f488(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0252f5fc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0252f608(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0252f614(void* p) { return false; }

extern "C" bool fn_0252f61c(void* p) { return false; }

extern "C" bool fn_0252f624(void* p) { return true; }

extern "C" bool fn_0252f62c(void* p) { return false; }

extern "C" bool fn_0252f634(void* p) { return false; }

extern "C" bool fn_0252f63c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0252f7a0(const void* object) {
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

extern "C" void* fn_0252f7a8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0252f7c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0252f7d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b6fc, data_1048b700, data_100d71a8, Token,
                            data_10485ed8, data_10486e88, data_100d7198, Token, data_10485ed0,
                            data_10486d38, data_100d7188);

extern "C" bool fn_0252f7dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
