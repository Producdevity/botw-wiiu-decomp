#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02bfbf88(void* p) { return true; }

extern "C" int data_101bdb94;

extern "C" int data_101bdcf4;

extern "C" void* fn_02bfbc78(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02bfbfa0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bfbc78(storage, a);
    *(const void**)((char*)storage + 12) = &data_101bdb94;
    *(const void**)((char*)storage + 36) = &data_101bdcf4;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    *(unsigned*)((char*)storage + 48) = 0;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" unsigned data_1050f898;

extern "C" float data_1050f89c;

extern "C" float data_1050f8a0;

extern "C" unsigned data_1050f8a4;

extern "C" const float data_101bdb8c;

extern "C" const float data_101bdb90;

extern "C" void fn_02bfc7f0() {
    data_1050f898 = 0;
    data_1050f89c = data_101bdb8c;
    data_1050f8a0 = data_101bdb90;
    data_1050f8a4 = 0x8004efu;
}

extern "C" bool fn_02bfc8c0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02bfc904(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bfc948(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bfca98(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bfcaa4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bfcab0(void*) { return false; }

extern "C" bool fn_02bfcab8(void*) { return false; }

extern "C" bool fn_02bfcac0(void* p) { return true; }

extern "C" bool fn_02bfcac8(void* p) { return false; }

extern "C" bool fn_02bfcad0(void* p) { return false; }

extern "C" bool fn_02bfcad8(void*) { return true; }

extern "C" void fn_02bfcae0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02bfcfa0(const void* object) {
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

extern "C" void* fn_02bfcfa8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02bfcfc8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bfcfd0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02bfcfdc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490174, data_10490648, data_101bda70, Pointer,
                            data_1049016c, data_10490644, data_101bda60, Pointer, data_10490160,
                            data_10490638, data_101bda50, Token, data_10485ed8, data_10486e88,
                            data_101bda40, Token, data_10485ed0, data_10486d38, data_101bda30);

extern "C" bool fn_02bfcfe8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
