#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03272d90(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1029d014[];

extern "C" void* fn_03272dd0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1029d014;
    return storage;
}

extern "C" bool fn_03273d3c(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_03273eb0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03273ebc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03273ec8(void*) { return false; }

extern "C" bool fn_03273ed0(void*) { return false; }

extern "C" bool fn_03273ed8(void* p) { return true; }

extern "C" bool fn_03273ee0(void*, void*) { return true; }

extern "C" void fn_03273ee8(void*) {}

extern "C" bool fn_03273eec(void* p) { return false; }

extern "C" bool fn_03273ef4(void* p) { return false; }

extern "C" bool fn_03273efc(void*) { return true; }

extern "C" void fn_03273f04(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_03274060(const void* object) {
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

extern "C" void* fn_03274068(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_03274088(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_03274090(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901dc, data_10492958, data_1029cd6c, Token,
                            data_10485ed8, data_10486e88, data_1029cd5c, Token, data_10485ed0,
                            data_10486d38, data_1029cd4c);

extern "C" bool fn_0327409c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
