#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028e53ac(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0253dd60(void*, const void*);

extern "C" unsigned char data_1015b570[];

extern "C" void* fn_028e53b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(180);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0253dd60(storage, a);
    *(const void**)((char*)storage + 12) = data_1015b570;
    *(unsigned char*)((char*)storage + 176) = 0;
    return storage;
}

extern "C" void fn_0253ddd4(void* object, unsigned flags);

extern "C" void fn_028e5420(void* object, unsigned flags) {
    teardown::destroy<fn_0253ddd4, 0, 0>(object, flags);
}

extern "C" unsigned data_104eefdc;

extern "C" float data_104eefe0;

extern "C" float data_104eefe4;

extern "C" unsigned data_104eefe8;

extern "C" const float data_1015b568;

extern "C" const float data_1015b56c;

extern "C" void fn_028e5594() {
    data_104eefdc = 0;
    data_104eefe0 = data_1015b568;
    data_104eefe4 = data_1015b56c;
    data_104eefe8 = 0x8004efu;
}

extern "C" bool fn_028e55d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028e55e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028e55ec(void*) { return false; }

extern "C" bool fn_028e55f4(void*) { return false; }

extern "C" bool fn_028e55fc(void* p) { return true; }

extern "C" bool fn_028e5604(void* p) { return false; }

extern "C" bool fn_028e560c(void*) { return true; }

extern "C" void fn_028e5614(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028e5624(const void* object) {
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

extern "C" void* fn_028e562c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028e564c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028e5654(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_028e5660(const unsigned char*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048dba8, data_1048dbac, data_1015b558, Pointer,
                            data_1048b7c0, data_1048b7c4, data_1015b548, Pointer, data_1048b520,
                            data_1048b524, data_1015b538, Token, data_10485ed8, data_10486e88,
                            data_1015b528, Token, data_10485ed0, data_10486d38, data_1015b518);

extern "C" bool fn_028e567c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
