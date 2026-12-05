#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02913bdc(void*, const void*);

extern "C" unsigned char data_101632d8[];

extern "C" void* fn_02914400(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_02913bdc(storage, arg);
    *(const void**)((char*)storage + 12) = data_101632d8;
    return storage;
}

extern "C" bool fn_029144c8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029144d4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029144e0(void*) { return false; }

extern "C" bool fn_029144e8(void*) { return false; }

extern "C" bool fn_029144f0(void* p) { return true; }

extern "C" bool fn_029144f8(void* p) { return false; }

extern "C" bool fn_02914500(void* p) { return false; }

extern "C" bool fn_02914508(void*) { return true; }

extern "C" void fn_02914510(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02914520(const void* object) {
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

extern "C" void* fn_02914528(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02914548(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02914550(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048dd94, data_1048dd98, data_101632b8, Pointer,
                            data_1048dd8c, data_1048dd90, data_101632a8, Pointer, data_1048dd74,
                            data_1048dd78, data_10163298, Token, data_10485ed8, data_10486e88,
                            data_10163288, Token, data_10485ed0, data_10486d38, data_10163278);

extern "C" bool fn_02914560(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02913c5c(void* object, unsigned flags);

extern "C" void fn_029146a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02913c5c, 0, 0>(object, release_flags);
}

extern "C" unsigned data_104f0ee8;

extern "C" float data_104f0eec;

extern "C" float data_104f0ef0;

extern "C" unsigned data_104f0ef4;

extern "C" const float data_10163474;

extern "C" const float data_10163478;

extern "C" void fn_029146f4() {
    data_104f0ee8 = 0;
    data_104f0eec = data_10163474;
    data_104f0ef0 = data_10163478;
    data_104f0ef4 = 0x8004efu;
}
