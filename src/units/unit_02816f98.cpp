#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_028156b8(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 60) + 0);
}

extern "C" bool fn_028171c0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02817334(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02817340(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0281734c(void* p) { return false; }

extern "C" bool fn_02817354(void* p) { return false; }

extern "C" bool fn_0281735c(void* p) { return true; }

extern "C" bool fn_02817364(void* p) { return false; }

extern "C" bool fn_0281736c(void* p) { return false; }

extern "C" bool fn_02817374(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028174d8(const void* object) {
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

extern "C" void* fn_028174e0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02817500(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02817508(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d334, data_1048d330, data_1013d260, Token,
                            data_10485ed8, data_10486e88, data_1013d250, Token, data_10485ed0,
                            data_10486d38, data_1013d240);

extern "C" bool fn_02817514(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const int data_10263910;

extern "C" const int data_1013d238;

namespace {
struct Storage {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_028175f8(void*, void* storage) {
    Storage* result = static_cast<Storage*>(storage);
    if (!result) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return;
    }
    result->second = &data_10263910;
    result->first = &data_1013d238;
}
