#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026a4a38(void* object, unsigned flags);

extern "C" void fn_02682ef0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_026a4a38, 0, 0>(object, release_flags);
}

extern "C" bool fn_02684a9c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02684c10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02684c1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02684c28(void* p) { return false; }

extern "C" bool fn_02684c30(void* p) { return false; }

extern "C" bool fn_02684c38(void* p) { return true; }

extern "C" bool fn_02684c40(void* p) { return false; }

extern "C" bool fn_02684c48(void* p) { return false; }

extern "C" bool fn_02684c50(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02684db4(const void* object) {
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

extern "C" void* fn_02684dbc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02684ddc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02684de4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c478, data_1048c474, data_10108bc0, Pointer,
                            data_1048c470, data_1048c46c, data_10108bb0, Pointer, data_1048b6fc,
                            data_1048b700, data_10108ba0, Token, data_10485ed8, data_10486e88,
                            data_10108b90, Token, data_10485ed0, data_10486d38, data_10108b80);

extern "C" bool fn_02684df0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
