#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02762748(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_0276279c(void* object) {
    *(unsigned char*)((char*)object + 62) = 0;
    return 1;
}

extern "C" bool fn_02763974(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02763980(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0276398c(void* p) { return false; }

extern "C" bool fn_02763994(void* p) { return false; }

extern "C" bool fn_0276399c(void* p) { return true; }

extern "C" bool fn_027639a4(void* p) { return false; }

extern "C" bool fn_027639ac(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_027639c4(const void* object) {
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

extern "C" void* fn_027639cc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027639ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027639f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048cc4c, data_1048cc48, data_101276e8, Token,
                            data_10485ed8, data_10486e88, data_101276d8, Token, data_10485ed0,
                            data_10486d38, data_101276c8);

extern "C" bool fn_02763a00(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
