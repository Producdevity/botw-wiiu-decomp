#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02bfdc24(void*, const void*);

extern "C" unsigned char data_101bddc4[];

extern "C" unsigned char data_101bddb4[];

extern "C" void* fn_02bfd128(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(76);
        if (!storage)
            return storage;
    }
    fn_02bfdc24(storage, arg);
    *(const void**)((char*)storage + 12) = data_101bddc4;
    *(const void**)((char*)storage + 36) = data_101bddb4;
    *(unsigned*)((char*)storage + 64) = 0;
    *(unsigned*)((char*)storage + 68) = 0;
    *(unsigned*)((char*)storage + 72) = 0;
    return storage;
}

extern "C" float fn_02bfd428(void* p) { return *(float*)(*(char**)((char*)p + 64) + 0); }

extern "C" unsigned char fn_02bfd434(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 68) + 0);
}

extern "C" unsigned char fn_02bfd440(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 72) + 0);
}

extern "C" unsigned data_1050f8a8;

extern "C" float data_1050f8ac;

extern "C" float data_1050f8b0;

extern "C" unsigned data_1050f8b4;

extern "C" const float data_101bdda8;

extern "C" const float data_101bddac;

extern "C" void fn_02bfd670() {
    data_1050f8a8 = 0;
    data_1050f8ac = data_101bdda8;
    data_1050f8b0 = data_101bddac;
    data_1050f8b4 = 0x8004efu;
}

extern "C" bool fn_02bfd75c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02bfd7a0(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02bfd7ac(void*) { return false; }

extern "C" bool fn_02bfd7b4(void*) { return false; }

extern "C" bool fn_02bfd7bc(void* p) { return true; }

extern "C" bool fn_02bfd7c4(void* p) { return false; }

extern "C" bool fn_02bfd7cc(void* p) { return false; }

extern "C" bool fn_02bfd7d4(void*) { return true; }

extern "C" void fn_02bfd7dc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02bfd97c(const void* object) {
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

extern "C" void* fn_02bfd984(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02bfd9a4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bfd9ac(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02bfd9b8(void* p) { return true; }

extern "C" bool fn_02bfd9c4(void* p) { return true; }

extern "C" const float data_101bddb0;

extern "C" float fn_02bfd9cc(void* p) { return data_101bddb0; }
