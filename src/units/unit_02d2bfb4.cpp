#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d2b998(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d2b9ec(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101e1b74[];

extern "C" void* fn_02d2b9f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101e1b74;
    return storage;
}

typedef unsigned short u16;

typedef unsigned int u32;

extern "C" int fn_037b7cac(void*);

extern "C" void fn_037b7e9c(void*, unsigned int, void*);

namespace {
struct Object {
    char padding_0[0x14];
    u16 value;
};
} // namespace

extern "C" void fn_02d2babc(void* object) {
    if (fn_037b7cac(object) != 0) {
        fn_037b7e9c(object, ((Object*)object)->value, 0);
    }
}

extern "C" bool fn_02d2bb00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02d2bb0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02d2bb18(void*) { return false; }

extern "C" bool fn_02d2bb20(void*) { return false; }

extern "C" bool fn_02d2bb28(void* p) { return true; }

extern "C" bool fn_02d2bb30(void*, void*) { return true; }

extern "C" void fn_02d2bb38(void*) {}

extern "C" bool fn_02d2bb40(void* p) { return false; }

extern "C" bool fn_02d2bb48(void* p) { return false; }

extern "C" bool fn_02d2bb50(void*) { return true; }

extern "C" void fn_02d2bb58(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02d2bb68(const void* object) {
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

extern "C" void* fn_02d2bb70(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d2bb90(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d2bb98(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049022c, data_10491274, data_101e1b5c, Token,
                            data_10485ed8, data_10486e88, data_101e1b4c, Token, data_10485ed0,
                            data_10486d38, data_101e1b3c);

extern "C" bool fn_02d2bba4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02d2bc60(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d2bcb4(const unsigned char*) { return false; }

extern "C" unsigned char data_101e1cf0[];

extern "C" void* fn_02d2bcbc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101e1cf0;
    return storage;
}

typedef int s32;

extern "C" void fn_02d8173c(void*);

extern "C" void fn_0344a898(void*, void*);

extern "C" void* fn_037966a8(void*);

extern "C" void fn_02d2bf64(void** object) {
    s32 value;
    fn_02d8173c(*object);
    void* target = fn_037966a8(*object);
    if (target != 0) {
        value = 1;
        fn_0344a898(target, &value);
    }
}

extern "C" bool fn_02d2c1dc(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02d2c1e8(void*) { return false; }

extern "C" bool fn_02d2c1f0(void*) { return false; }

extern "C" bool fn_02d2c1f8(void* p) { return true; }

extern "C" bool fn_02d2c204(void* p) { return false; }

extern "C" bool fn_02d2c20c(void* p) { return false; }

extern "C" bool fn_02d2c214(void*) { return true; }

extern "C" void fn_02d2c21c(void*) {}

extern "C" int fn_02d2c22c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_02d2c234(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d2c254(void*, const void*) { return false; }

extern "C" void fn_02d2c25c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
