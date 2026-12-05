#include "botw/lookup_payload.h"

extern "C" bool fn_02bfe824(void* p) { return false; }

extern "C" const float data_101be008;

extern "C" float fn_02bfe82c(void* p) { return data_101be008; }

extern "C" int data_101be25c;

extern "C" int data_101be404;

extern "C" void* fn_02bfdc24(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02bfe844(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02bfdc24(storage, a);
    *(const void**)((char*)storage + 12) = &data_101be25c;
    *(const void**)((char*)storage + 36) = &data_101be404;
    *(unsigned*)((char*)storage + 64) = 0;
    *(unsigned*)((char*)storage + 68) = 0;
    *(unsigned*)((char*)storage + 72) = 0;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" float fn_02bfeb50(void* p) { return *(float*)(*(char**)((char*)p + 64) + 0); }

namespace {
struct Object {
    char padding_0[0x44];
    int* source_44;
    char padding_48[4];
    int value_4c;
};
} // namespace

extern "C" int fn_02c10774(int value);

extern "C" void fn_02bfeb80(void* object) {
    Object* view = (Object*)object;
    int value = *view->source_44;
    view->value_4c = value;
    if (fn_02c10774(value) == 0) {
        view->value_4c = 0;
    }
}

extern "C" unsigned data_1050f8c8;

extern "C" float data_1050f8cc;

extern "C" float data_1050f8d0;

extern "C" unsigned data_1050f8d4;

extern "C" const float data_101be254;

extern "C" const float data_101be258;

extern "C" void fn_02bfed28() {
    data_1050f8c8 = 0;
    data_1050f8cc = data_101be254;
    data_1050f8d0 = data_101be258;
    data_1050f8d4 = 0x8004efu;
}

extern "C" bool fn_02bfee14(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02bfee58(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bfee9c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02bfeea8(void*) { return false; }

extern "C" bool fn_02bfeeb0(void*) { return false; }

extern "C" bool fn_02bfeeb8(void* p) { return true; }

extern "C" bool fn_02bfeec0(void* p) { return false; }

extern "C" bool fn_02bfeec8(void* p) { return false; }

extern "C" bool fn_02bfeed0(void*) { return true; }

extern "C" void fn_02bfeed8(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02bff208(const void* object) {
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

extern "C" void* fn_02bff210(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02bff230(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bff238(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02bff244(void* p) { return true; }

extern "C" bool fn_02bff250(void* p) { return true; }

extern "C" bool fn_02bff258(void* p) { return false; }
