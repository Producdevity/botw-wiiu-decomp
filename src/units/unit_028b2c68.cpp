#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0297c4b0(void*, const void*);

extern "C" unsigned char data_10155aa8[];

extern "C" void* fn_028b2910(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(192);
        if (!storage)
            return storage;
    }
    fn_0297c4b0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10155aa8;
    return storage;
}

extern "C" void fn_0297c644(void* object, unsigned flags);

extern "C" void fn_028b2974(void* object, unsigned flags) {
    teardown::destroy<fn_0297c644, 0, 0>(object, flags);
}

extern "C" unsigned data_104ed43c;

extern "C" float data_104ed440;

extern "C" float data_104ed444;

extern "C" unsigned data_104ed448;

extern "C" const float data_10155aa0;

extern "C" const float data_10155aa4;

extern "C" void fn_028b2c68() {
    data_104ed43c = 0;
    data_104ed440 = data_10155aa0;
    data_104ed444 = data_10155aa4;
    data_104ed448 = 0x8004efu;
}

extern "C" bool fn_028b2ca8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028b2cb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028b2cc0(void*) { return false; }

extern "C" bool fn_028b2cc8(void*) { return false; }

extern "C" bool fn_028b2cd0(void* p) { return true; }

extern "C" bool fn_028b2cd8(void* p) { return false; }

extern "C" bool fn_028b2ce0(void*) { return true; }

extern "C" void fn_028b2ce8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028b2cf8(const void* object) {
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

extern "C" void* fn_028b2d00(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028b2d20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028b2d28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" float fn_028b2d34(void* p) { return *(float*)(*(char**)((char*)p + 40) + 0); }

extern "C" float fn_028b2d40(void* p) { return *(float*)(*(char**)((char*)p + 44) + 0); }

extern "C" unsigned char fn_028b2d4c(void* p) { return *((unsigned char*)p + 149); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048daf8, data_1048dafc, data_10155a60, Pointer,
                            data_1048a784, data_1048b7c8, data_10155a50, Pointer, data_10485ed8,
                            data_10486e88, data_10155a40, Pointer, data_10485ed0, data_10486d38,
                            data_10155a30);

extern "C" bool fn_028b2d54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
