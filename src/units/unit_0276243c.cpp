#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02761d18(void*, const void*);

extern "C" unsigned char data_101275a0[];

extern "C" void* fn_02762224(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02761d18(storage, a);
    *(const void**)((char*)storage + 12) = data_101275a0;
    *(unsigned*)((char*)storage + 36) = 0;
    return storage;
}

extern "C" void fn_02761d84(void* object, unsigned flags);

extern "C" void fn_02762290(void* object, unsigned flags) {
    teardown::destroy<fn_02761d84, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_02761f90(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10127590;

namespace {
struct Fn02762330Self {
    char unknown_0[0x24];
    char member_24[1];
};

struct Fn02762330Self2 {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02762330(void* object) {
    Fn02762330Self2 pair;

    fn_02761f90(object);
    pair.second = &data_10263910;
    pair.first = &data_10127590;
    fn_030e9b44(object, static_cast<Fn02762330Self*>(object)->member_24, &pair.first);
}

extern "C" unsigned data_104e30b8;

extern "C" float data_104e30bc;

extern "C" float data_104e30c0;

extern "C" unsigned data_104e30c4;

extern "C" const float data_10127598;

extern "C" const float data_1012759c;

extern "C" void fn_0276243c() {
    data_104e30b8 = 0;
    data_104e30bc = data_10127598;
    data_104e30c0 = data_1012759c;
    data_104e30c4 = 0x8004efu;
}

extern "C" bool fn_0276247c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02762488(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02762494(void*) { return false; }

extern "C" bool fn_0276249c(void*) { return false; }

extern "C" bool fn_027624a4(void* p) { return true; }

extern "C" bool fn_027624ac(void* p) { return false; }

extern "C" bool fn_027624b4(void*) { return true; }

extern "C" void fn_027624bc(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027624cc(const void* object) {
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

extern "C" void* fn_027624d4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027624f4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027624fc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cc40, data_1048cc44, data_10127580, Pointer,
                            data_1048cc30, data_1048cc34, data_10127570, Pointer, data_10485ed8,
                            data_10486e88, data_10127560, Pointer, data_10485ed0, data_10486d38,
                            data_10127550);

extern "C" bool fn_02762508(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
