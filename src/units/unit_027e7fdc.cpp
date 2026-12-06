#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027e7dac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_027e7f5c(void* p) { return true; }

extern "C" bool fn_027e8030(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027e803c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027e8048(void* p) { return false; }

extern "C" bool fn_027e8050(void* p) { return false; }

extern "C" bool fn_027e8058(void* p) { return true; }

extern "C" bool fn_027e8060(void* p) { return false; }

extern "C" bool fn_027e8068(void* p) { return false; }

extern "C" bool fn_027e8070(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027e8088(const void* object) {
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

extern "C" void* fn_027e8090(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027e80b0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e80b8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cffc, data_1048d000, data_10136be4, Token,
                            data_10485ed8, data_10486e88, data_10136bac, Token, data_10485ed0,
                            data_10486d38, data_10136b9c);

extern "C" bool fn_027e80c4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
