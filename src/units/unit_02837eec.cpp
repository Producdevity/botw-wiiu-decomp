#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02837620(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0283417c(void*, const void*);

extern "C" unsigned char data_10141f1c[];

extern "C" void* fn_02837660(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(84);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0283417c(storage, a);
    *(const void**)((char*)storage + 12) = data_10141f1c;
    *(unsigned char*)((char*)storage + 80) = 0;
    return storage;
}

extern "C" void fn_02834298(void* object, unsigned flags);

extern "C" void fn_028376cc(void* object, unsigned flags) {
    teardown::destroy<fn_02834298, 0, 0>(object, flags);
}

extern "C" unsigned data_104e8dd8;

extern "C" float data_104e8ddc;

extern "C" float data_104e8de0;

extern "C" unsigned data_104e8de4;

extern "C" const float data_10141f14;

extern "C" const float data_10141f18;

extern "C" void fn_02837eec() {
    data_104e8dd8 = 0;
    data_104e8ddc = data_10141f14;
    data_104e8de0 = data_10141f18;
    data_104e8de4 = 0x8004efu;
}

extern "C" bool fn_02837f2c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02837f38(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02837f44(void*) { return false; }

extern "C" bool fn_02837f4c(void*) { return false; }

extern "C" bool fn_02837f54(void* p) { return true; }

extern "C" bool fn_02837f5c(void* p) { return false; }

extern "C" bool fn_02837f64(void* p) { return false; }

extern "C" bool fn_02837f6c(void*) { return true; }

extern "C" void fn_02837f74(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02837f84(const void* object) {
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

extern "C" void* fn_02837f8c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02837fac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02837fb4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d4d8, data_1048d4dc, data_10141ee8, Pointer,
                            data_1048d4c4, data_1048d4c8, data_10141ed8, Pointer, data_10486fb0,
                            data_1048d4a0, data_10141ec8, Token, data_10485ed8, data_10486e88,
                            data_10141eb8, Token, data_10485ed0, data_10486d38, data_10141ea8);

extern "C" bool fn_02837fc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
