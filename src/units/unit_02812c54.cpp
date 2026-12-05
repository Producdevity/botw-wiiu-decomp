#include "botw/teardown.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0280cf80(void*, const void*);

extern "C" unsigned char data_1013cc0c[];

extern "C" void* fn_028124ac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_0280cf80(storage, arg);
    *(const void**)((char*)storage + 12) = data_1013cc0c;
    return storage;
}

extern "C" void fn_0280d134(void* object, unsigned flags);

extern "C" void fn_02812510(void* object, unsigned flags) {
    teardown::destroy<fn_0280d134, 0, 0>(object, flags);
}

extern "C" unsigned data_104e77c8;

extern "C" float data_104e77cc;

extern "C" float data_104e77d0;

extern "C" unsigned data_104e77d4;

extern "C" const float data_1013cc04;

extern "C" const float data_1013cc08;

extern "C" void fn_02812c54() {
    data_104e77c8 = 0;
    data_104e77cc = data_1013cc04;
    data_104e77d0 = data_1013cc08;
    data_104e77d4 = 0x8004efu;
}

extern "C" bool fn_02812c94(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02812e08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02812e14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02812e20(void*) { return false; }

extern "C" bool fn_02812e28(void*) { return false; }

extern "C" bool fn_02812e30(void* p) { return true; }

extern "C" bool fn_02812e38(void* p) { return false; }

extern "C" bool fn_02812e40(void*) { return true; }

extern "C" void fn_02812e48(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028130f0(const void* object) {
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

extern "C" void* fn_028130f8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02813118(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02813120(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d310, data_1048d314, data_1013cb9c, Pointer,
                            data_1048d2c8, data_1048d2cc, data_1013cb8c, Pointer, data_1048d0d8,
                            data_1048d0dc, data_1013cb6c, Token, data_10485ed8, data_10486e88,
                            data_1013cb5c, Token, data_10485ed0, data_10486d38, data_1013cb4c);

extern "C" bool fn_0281312c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
