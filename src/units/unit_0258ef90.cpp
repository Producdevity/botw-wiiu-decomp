#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100e7768[];

extern "C" void* fn_0258e9c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100e7768;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" bool fn_0258efe4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0258f028(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0258f19c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0258f1a8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0258f1b4(void*) { return false; }

extern "C" bool fn_0258f1bc(void*) { return false; }

extern "C" bool fn_0258f1c4(void* p) { return true; }

extern "C" bool fn_0258f1cc(void*, void*) { return true; }

extern "C" void fn_0258f1d4(void*) {}

extern "C" bool fn_0258f1d8(void* p) { return false; }

extern "C" bool fn_0258f1e0(void* p) { return false; }

extern "C" bool fn_0258f1e8(void*) { return true; }

extern "C" void fn_0258f1f0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0258f4dc(const void* object) {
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

extern "C" void* fn_0258f4e4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0258f504(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0258f50c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048bc08, data_1048bc0c, data_100e76f8, Token,
                            data_10485ed8, data_10486e88, data_100e76e8, Token, data_10485ed0,
                            data_10486d38, data_100e76d8);

extern "C" bool fn_0258f518(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
