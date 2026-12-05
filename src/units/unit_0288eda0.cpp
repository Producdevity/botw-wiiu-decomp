#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02898410(void*, const void*);

extern "C" unsigned char data_1014f09c[];

extern "C" void* fn_0288ebf0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02898410(storage, a);
    *(const void**)((char*)storage + 12) = data_1014f09c;
    *(unsigned char*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0288ec5c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0288ecb0(void*, void*) { return true; }

extern "C" void fn_02898520(void* object);

extern "C" int fn_02c19940(void* owner);

namespace {
struct Object {
    void* owner;
    char padding_4[0x28];
    signed char flag;
};
} // namespace

extern "C" void fn_0288ecec(void* object) {
    Object* view = static_cast<Object*>(object);
    if (fn_02c19940(view->owner) != 0) {
        view->flag = 1;
    }
    fn_02898520(object);
}

extern "C" void fn_0288ed34(void*) {}

extern "C" unsigned data_104ec1f8;

extern "C" float data_104ec1fc;

extern "C" float data_104ec200;

extern "C" unsigned data_104ec204;

extern "C" const float data_1014f094;

extern "C" const float data_1014f098;

extern "C" void fn_0288eda0() {
    data_104ec1f8 = 0;
    data_104ec1fc = data_1014f094;
    data_104ec200 = data_1014f098;
    data_104ec204 = 0x8004efu;
}

extern "C" bool fn_0288ede0(void*) { return false; }

extern "C" bool fn_0288ede8(void*) { return false; }

extern "C" bool fn_0288edf0(void* p) { return true; }

extern "C" bool fn_0288edf8(void* p) { return false; }

extern "C" bool fn_0288ee00(void* p) { return false; }

extern "C" bool fn_0288ee08(void*) { return true; }

extern "C" void fn_0288ee10(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0288ee14(const void* object) {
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

extern "C" void* fn_0288ee1c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0288ee3c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0288ee44(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0288ef3c(void* p) { return false; }

extern "C" bool fn_0288ef44(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d900, data_1048d904, data_1014f084, Pointer,
                            data_1048b1b4, data_1048b1b8, data_1014f074, Pointer, data_10485ed8,
                            data_10486e88, data_1014f064, Pointer, data_10485ed0, data_10486d38,
                            data_1014f054);

extern "C" bool fn_0288ef4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
