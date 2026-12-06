#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026df8fc(void* p) { return true; }

extern "C" void fn_0317f700(void*, int);

namespace {
struct Target {
    char unknown_0[0x38C];
    void* handle;
};
struct Holder {
    Target* target;
};
} // namespace

extern "C" void fn_026e08c4(void** object) {
    void* handle;

    handle = ((Holder*)object)->target->handle;
    if (handle != 0) {
        fn_0317f700(handle, 1);
        fn_0317f700(handle, 0);
    }
}

extern "C" bool fn_026e0a00(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026e0b74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e0b80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e0b8c(void* p) { return false; }

extern "C" bool fn_026e0b94(void* p) { return false; }

extern "C" bool fn_026e0b9c(void* p) { return true; }

extern "C" bool fn_026e0ba4(void* p) { return false; }

extern "C" bool fn_026e0bac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026e0d10(const void* object) {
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

extern "C" void* fn_026e0d18(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026e0d38(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e0d40(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_026e0d50(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c770, data_1048c774, data_10116070, Token,
                            data_10485ed8, data_10486e88, data_10116060, Token, data_10485ed0,
                            data_10486d38, data_10116050);

extern "C" bool fn_026e0d58(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
