#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0261928c(void*, const void*);

extern "C" unsigned char data_100f7660[];

extern "C" void* fn_02616210(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0261928c(storage, a);
    *(const void**)((char*)storage + 12) = data_100f7660;
    *(unsigned*)((char*)storage + 92) = 0;
    return storage;
}

extern "C" void fn_02619318(void* object, unsigned flags);

extern "C" void fn_0261627c(void* object, unsigned flags) {
    teardown::destroy<fn_02619318, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_026197f0(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100f764c;

namespace {
struct Object {
    char padding_5C[0x5C];
    char member;
};
} // namespace

extern "C" void fn_026162dc(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_026197f0(object);
    registration.second = &data_10263910;
    registration.first = &data_100f764c;
    fn_030e9be0(object, &((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104d6b84;

extern "C" float data_104d6b88;

extern "C" float data_104d6b8c;

extern "C" unsigned data_104d6b90;

extern "C" const float data_100f7658;

extern "C" const float data_100f765c;

extern "C" void fn_02616548() {
    data_104d6b84 = 0;
    data_104d6b88 = data_100f7658;
    data_104d6b8c = data_100f765c;
    data_104d6b90 = 0x8004efu;
}

extern "C" bool fn_02616588(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02616594(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026165a0(void*) { return false; }

extern "C" bool fn_026165a8(void*) { return false; }

extern "C" bool fn_026165b0(void* p) { return true; }

extern "C" bool fn_026165b8(void* p) { return false; }

extern "C" bool fn_026165c0(void* p) { return false; }

extern "C" bool fn_026165c8(void*) { return true; }

extern "C" void fn_026165d0(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_026165e0(const void* object) {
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

extern "C" void* fn_026165e8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02616608(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02616610(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void fn_0261661c(void* p, float* out) {
    const char* q = (const char*)p;
    out[0] = *(const float*)(q + 72);
    out[1] = *(const float*)(q + 76);
    out[2] = *(const float*)(q + 80);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048bfc4, data_1048bfc8, data_100f763c, Pointer,
                            data_1048bfbc, data_1048bfc0, data_100f762c, Pointer, data_1048bfac,
                            data_1048bfb0, data_100f761c, Token, data_10485ed8, data_10486e88,
                            data_100f760c, Token, data_10485ed0, data_10486d38, data_100f75fc);

extern "C" bool fn_02616638(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
