#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032717d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1029c87c[];

extern "C" void* fn_03271824(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_1029c87c;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_03271890(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_032718e4(void*, void*) { return true; }

namespace {
struct Object {
    void* owner;
    char padding_4[0x1C];
    signed char value_20;
};
} // namespace

extern "C" int fn_0339a0d0(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" int data_1029c86c;

extern "C" void fn_032718ec(void* object) {
    Object* view = (Object*)object;
    view->value_20 = fn_0339a0d0(view->owner);
    fn_037b8284(object, &data_1029c86c, 0);
}

extern "C" void fn_032719a4(void*) {}

extern "C" unsigned data_1054ca20;

extern "C" float data_1054ca24;

extern "C" float data_1054ca28;

extern "C" unsigned data_1054ca2c;

extern "C" const float data_1029c874;

extern "C" const float data_1029c878;

extern "C" void fn_032719ac() {
    data_1054ca20 = 0;
    data_1054ca24 = data_1029c874;
    data_1054ca28 = data_1029c878;
    data_1054ca2c = 0x8004efu;
}

extern "C" bool fn_032719ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032719f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03271a04(void*) { return false; }

extern "C" bool fn_03271a0c(void*) { return false; }

extern "C" bool fn_03271a14(void* p) { return true; }

extern "C" bool fn_03271a1c(void* p) { return false; }

extern "C" bool fn_03271a24(void* p) { return false; }

extern "C" bool fn_03271a2c(void*) { return true; }

extern "C" void fn_03271a34(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_03271a44(const void* object) {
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

extern "C" void* fn_03271a4c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_03271a6c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_03271a74(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049015c, data_10492950, data_1029c85c, Token,
                            data_10485ed8, data_10486e88, data_1029c84c, Token, data_10485ed0,
                            data_10486d38, data_1029c83c);

extern "C" bool fn_03271a80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
