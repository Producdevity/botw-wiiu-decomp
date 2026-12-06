#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027b0c74(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_027b0cc8(void* p) { return true; }

extern "C" bool fn_027b1a50(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_027b1ba0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027b1bac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027b1bb8(void* p) { return false; }

extern "C" bool fn_027b1bc0(void* p) { return false; }

extern "C" bool fn_027b1bc8(void* p) { return true; }

extern "C" bool fn_027b1bd0(void* p) { return false; }

extern "C" bool fn_027b1bd8(void* p) { return false; }

extern "C" bool fn_027b1be0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027b1f38(const void* object) {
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

extern "C" void* fn_027b1f40(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027b1f60(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027b1f68(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce78, data_1048ce7c, data_1012fea0, Token,
                            data_10485ed8, data_10486e88, data_1012fe90, Token, data_10485ed0,
                            data_10486d38, data_1012fe80);

extern "C" bool fn_027b1f74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
