#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_027fe7bc(void*, const void*);

extern "C" unsigned char data_1014355c[];

extern "C" void* fn_02840804(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_027fe7bc(storage, a);
    *(const void**)((char*)storage + 12) = data_1014355c;
    *(unsigned char*)((char*)storage + 36) = 0;
    *(unsigned char*)((char*)storage + 37) = 0;
    return storage;
}

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_02840874(void* object, unsigned flags) {
    teardown::destroy<fn_027fe828, 0, 0>(object, flags);
}

extern "C" unsigned data_104e9250;

extern "C" float data_104e9254;

extern "C" float data_104e9258;

extern "C" unsigned data_104e925c;

extern "C" const float data_10143554;

extern "C" const float data_10143558;

extern "C" void fn_028409cc() {
    data_104e9250 = 0;
    data_104e9254 = data_10143554;
    data_104e9258 = data_10143558;
    data_104e925c = 0x8004efu;
}

extern "C" bool fn_02840a0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02840a18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02840a24(void*) { return false; }

extern "C" bool fn_02840a2c(void*) { return false; }

extern "C" bool fn_02840a34(void* p) { return true; }

extern "C" bool fn_02840a3c(void* p) { return false; }

extern "C" bool fn_02840a44(void* p) { return false; }

extern "C" bool fn_02840a4c(void*) { return true; }

extern "C" void fn_02840a54(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02840a64(const void* object) {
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

extern "C" void* fn_02840a6c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02840a8c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02840a94(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d540, data_1048d544, data_10143524, Pointer,
                            data_1048d0d8, data_1048d0dc, data_10143514, Pointer, data_10485ed8,
                            data_10486e88, data_10143504, Pointer, data_10485ed0, data_10486d38,
                            data_101434f4);

extern "C" bool fn_02840aa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
