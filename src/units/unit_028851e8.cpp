#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02507a70(void*, const void*);

extern "C" unsigned char data_1014d534[];

extern "C" void* fn_02884b3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(700);
        if (!storage)
            return storage;
    }
    fn_02507a70(storage, arg);
    *(const void**)((char*)storage + 12) = data_1014d534;
    return storage;
}

extern "C" void fn_02507b20(void* object, unsigned flags);

extern "C" void fn_02884ba0(void* object, unsigned flags) {
    teardown::destroy<fn_02507b20, 0, 0>(object, flags);
}

extern "C" bool fn_02885410(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0288541c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02885428(void*) { return false; }

extern "C" bool fn_02885430(void*) { return false; }

extern "C" bool fn_02885438(void* p) { return true; }

extern "C" bool fn_02885440(void* p) { return false; }

extern "C" bool fn_02885448(void*) { return true; }

extern "C" void fn_02885450(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028855ac(const void* object) {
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

extern "C" void* fn_028855b4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028855d4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028855dc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" int fn_028855e8(void* p) { return 9; }

extern "C" bool fn_028855f0(void* p) { return false; }

extern "C" bool fn_028855fc(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d858, data_1048d85c, data_1014d500, Pointer,
                            data_1048b558, data_1048b55c, data_1014d4f0, Pointer, data_1048b490,
                            data_1048b494, data_1014d4d0, Token, data_10485ed8, data_10486e88,
                            data_1014d4c0, Token, data_10485ed0, data_10486d38, data_1014d4b0);

extern "C" bool fn_02885604(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
