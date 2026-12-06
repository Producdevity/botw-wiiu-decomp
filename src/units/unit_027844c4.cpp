#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned fn_027843a8(void* p) { return *(unsigned*)((char*)p + 600); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0277ff18(void*, const void*);

extern "C" unsigned char data_1012bd94[];

extern "C" void* fn_027843b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(644);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0277ff18(storage, a);
    *(const void**)((char*)storage + 12) = data_1012bd94;
    *(unsigned*)((char*)storage + 640) = 0;
    return storage;
}

extern "C" void fn_0277ff98(void* object, unsigned flags);

extern "C" void fn_0278441c(void* object, unsigned flags) {
    teardown::destroy<fn_0277ff98, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_027801f0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1012bd7c;

namespace {
struct Object {
    unsigned char unknown_0[0x280];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02784470(void* object) {
    Registration registration;

    fn_027801f0(object);
    registration.second = &data_10263910;
    registration.first = &data_1012bd7c;
    fn_030e9be0(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02784518(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02784524(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02784530(void*) { return false; }

extern "C" bool fn_02784538(void*) { return false; }

extern "C" bool fn_02784540(void* p) { return true; }

extern "C" bool fn_02784548(void* p) { return false; }

extern "C" bool fn_02784550(void* p) { return false; }

extern "C" bool fn_02784558(void*) { return true; }

extern "C" void fn_02784560(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02784570(const void* object) {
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

extern "C" void* fn_02784578(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02784598(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027845a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_027845ac(void* p) { return (char*)p + 628; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048cda0, data_1048cda4, data_1012bd6c, Pointer,
                            data_1048cd98, data_1048cd9c, data_1012bd5c, Pointer, data_1048b82c,
                            data_1048b828, data_1012bd4c, Token, data_10485ed8, data_10486e88,
                            data_1012bd3c, Token, data_10485ed0, data_10486d38, data_1012bd2c);

extern "C" bool fn_027845b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
