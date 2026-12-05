#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026534e4(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" void* fn_0295aac0(void* object);

extern "C" void* fn_02653560(void* object) { return fn_0295aac0(*(char**)object); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02654338(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_02654470(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0265447c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02654488(void* p) { return false; }

extern "C" bool fn_02654490(void* p) { return false; }

extern "C" bool fn_02654498(void* p) { return true; }

extern "C" bool fn_026544a0(void* p) { return false; }

extern "C" bool fn_026544a8(void* p) { return false; }

extern "C" bool fn_026544b0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026544c8(const void* object) {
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
    unsigned char storage[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_026544d0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026544f0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026544f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c1fc, data_1048c1f8, data_10100da8, Token,
                            data_10485ed8, data_10486e88, data_10100d98, Token, data_10485ed0,
                            data_10486d38, data_10100d88);

extern "C" bool fn_02654504(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
