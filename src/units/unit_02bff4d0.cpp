#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02bfabc0(void*, const void*);

extern "C" unsigned char data_101be468[];

extern "C" unsigned char data_101be5a0[];

extern "C" void* fn_02bff3e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bfabc0(storage, a);
    *(const void**)((char*)storage + 12) = data_101be468;
    *(const void**)((char*)storage + 36) = data_101be5a0;
    return storage;
}

extern "C" unsigned data_1050f8d8;

extern "C" float data_1050f8dc;

extern "C" float data_1050f8e0;

extern "C" unsigned data_1050f8e4;

extern "C" const float data_101be460;

extern "C" const float data_101be464;

extern "C" void fn_02bff4d0() {
    data_1050f8d8 = 0;
    data_1050f8dc = data_101be460;
    data_1050f8e0 = data_101be464;
    data_1050f8e4 = 0x8004efu;
}

extern "C" bool fn_02bff590(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bff59c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bff5a8(void*) { return false; }

extern "C" bool fn_02bff5b0(void*) { return false; }

extern "C" bool fn_02bff5b8(void* p) { return true; }

extern "C" bool fn_02bff5c0(void* p) { return false; }

extern "C" bool fn_02bff5c8(void* p) { return false; }

extern "C" bool fn_02bff5d0(void*) { return true; }

extern "C" void fn_02bff5d8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02bff5e8(const void* object) {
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

extern "C" void* fn_02bff5f0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02bff610(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bff618(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02bff624(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10490180, data_10490658, data_101be444, Pointer,
                            data_10490160, data_10490638, data_101be434, Pointer, data_10485ed8,
                            data_10486e88, data_101be424, Pointer, data_10485ed0, data_10486d38,
                            data_101be414);

extern "C" bool fn_02bff638(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
