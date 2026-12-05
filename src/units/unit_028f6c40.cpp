#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02621ebc(void*, const void*);

extern "C" unsigned char data_1015de84[];

extern "C" void* fn_028f695c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(108);
        if (!storage)
            return storage;
    }
    fn_02621ebc(storage, arg);
    *(const void**)((char*)storage + 12) = data_1015de84;
    return storage;
}

extern "C" void fn_02622004(void* object, unsigned flags);

extern "C" void fn_028f69c0(void* object, unsigned flags) {
    teardown::destroy<fn_02622004, 0, 0>(object, flags);
}

extern "C" bool fn_028f6e68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028f6e74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028f6e80(void*) { return false; }

extern "C" bool fn_028f6e88(void*) { return false; }

extern "C" bool fn_028f6e90(void* p) { return true; }

extern "C" bool fn_028f6e98(void* p) { return false; }

extern "C" bool fn_028f6ea0(void* p) { return false; }

extern "C" bool fn_028f6ea8(void*) { return true; }

extern "C" void fn_028f6eb0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028f6ec0(const void* object) {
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

extern "C" void* fn_028f6ec8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028f6ee8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028f6ef0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028f6efc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048dc50, data_1048dc54, data_1015de00, Pointer,
                            data_1048c02c, data_1048c030, data_1015ddf0, Pointer, data_1048b1d4,
                            data_1048b1d8, data_1015dde0, Token, data_10485ed8, data_10486e88,
                            data_1015ddd0, Token, data_10485ed0, data_10486d38, data_1015ddc0);

extern "C" bool fn_028f6f04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
