#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02720cc0(void* p) { return true; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02720cc8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1011d8b8[];

extern "C" void* fn_02720d1c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1011d8b8;
    *(unsigned*)((char*)storage + 32) = 0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_02720d8c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02720e38(void*, void*) { return true; }

extern "C" void fn_02721298(void*) {}

extern "C" bool fn_02721730(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02721774(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_027217b8(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0272192c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02721938(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02721944(void*) { return false; }

extern "C" bool fn_0272194c(void*) { return false; }

extern "C" bool fn_02721954(void* p) { return true; }

extern "C" bool fn_0272195c(void* p) { return false; }

extern "C" bool fn_02721964(void* p) { return false; }

extern "C" bool fn_0272196c(void*) { return true; }

extern "C" void fn_02721974(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02721df0(const void* object) {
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

extern "C" void* fn_02721df8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02721e18(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02721e20(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c8e4, data_1048c8e8, data_1011d818, Token,
                            data_10485ed8, data_10486e88, data_1011d808, Token, data_10485ed0,
                            data_10486d38, data_1011d7f8);

extern "C" bool fn_02721e2c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
