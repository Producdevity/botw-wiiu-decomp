#include "botw/runtime_type_chain.h"

namespace {
struct InferredObject {
    unsigned char value;
};
} // namespace

extern "C" void fn_02bfdd3c(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02bfdd4c(void* p) { *((unsigned char*)p + 0) = 0; }

extern "C" bool fn_02bfddfc(void* p, unsigned mask) {
    unsigned char bits = mask;
    return (*(unsigned char*)((char*)p + 0) & bits) != 0;
}

extern "C" void fn_02bfde14(InferredObject* object, unsigned int bits) {
    object->value = static_cast<unsigned char>(object->value | bits);
}

extern "C" void fn_02bfe014(void* p, unsigned char mask) { *((unsigned char*)p + 0) &= ~mask; }

extern "C" const float data_101bdfbc;

namespace {
typedef float (*FloatGetter)(void*);

struct Object {
    char unknown_0[0xC];
    FloatGetter* vtable;
};
} // namespace

extern "C" bool fn_02bfe40c(void* object) {
    void* receiver;
    int slot;
    FloatGetter* vtable = ((Object*)object)->vtable;
    slot = 0x17C / sizeof(FloatGetter);
    receiver = object;
    return vtable[slot](receiver) == data_101bdfbc;
}

extern "C" unsigned data_1050f8b8;

extern "C" float data_1050f8bc;

extern "C" float data_1050f8c0;

extern "C" unsigned data_1050f8c4;

extern "C" const float data_101be000;

extern "C" const float data_101be004;

extern "C" void fn_02bfe450() {
    data_1050f8b8 = 0;
    data_1050f8bc = data_101be000;
    data_1050f8c0 = data_101be004;
    data_1050f8c4 = 0x8004efu;
}

extern "C" bool fn_02bfe638(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02bfe644(void* p) { return false; }

extern "C" bool fn_02bfe64c(void* p) { return false; }

extern "C" bool fn_02bfe654(void* p) { return true; }

extern "C" bool fn_02bfe65c(void* p) { return false; }

extern "C" bool fn_02bfe664(void* p) { return false; }

extern "C" bool fn_02bfe66c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02bfe684(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02bfe68c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02bfe6ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02bfe6b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02bfe6c0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490170, data_1049064c, data_101bdfac, Pointer,
                            data_1049016c, data_10490644, data_101bdf9c, Pointer, data_10490160,
                            data_10490638, data_101bdf8c, Token, data_10485ed8, data_10486e88,
                            data_101bdf7c, Token, data_10485ed0, data_10486d38, data_101bdf6c);

extern "C" bool fn_02bfe6d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02bfe810(void* p) { return true; }

extern "C" float fn_02bfe818(void* p) { return data_101bdfbc; }
