#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d00688(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d006dc(const unsigned char*) { return false; }

extern "C" bool fn_02d006e4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101de6f4[];

extern "C" void* fn_02d006ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101de6f4;
    return storage;
}

extern "C" bool fn_02d00ca8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02d00cb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02d00cc0(void*) { return false; }

extern "C" bool fn_02d00cc8(void*) { return false; }

extern "C" bool fn_02d00cd0(void* p) { return true; }

extern "C" bool fn_02d00cdc(void* p) { return false; }

extern "C" bool fn_02d00ce4(void* p) { return false; }

extern "C" bool fn_02d00cec(void*) { return true; }

extern "C" void fn_02d00cf4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02d00d04(const void* object) {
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

extern "C" void* fn_02d00d0c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d00d2c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d00d34(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901e8, data_10491190, data_101de6ac, Token,
                            data_10485ed8, data_10486e88, data_101de69c, Token, data_10485ed0,
                            data_10486d38, data_101de68c);

extern "C" bool fn_02d00d50(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
