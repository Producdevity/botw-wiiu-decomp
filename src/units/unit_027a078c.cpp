#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_1012ea88[];

extern "C" void* fn_0279fc04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1012ea88;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0279fc68(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0279fcbc(void*, void*) { return true; }

extern "C" void fn_0279fccc(void*) {}

extern "C" bool fn_0279fcd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0279fce0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0279fcec(void*) { return false; }

extern "C" bool fn_0279fcf4(void*) { return false; }

extern "C" bool fn_0279fcfc(void* p) { return true; }

extern "C" bool fn_0279fd04(void* p) { return false; }

extern "C" bool fn_0279fd0c(void* p) { return false; }

extern "C" bool fn_0279fd14(void*) { return true; }

extern "C" void fn_0279fd1c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0279fd2c(const void* object) {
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

extern "C" void* fn_0279fd34(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0279fd54(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0279fd5c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ce40, data_1048ce44, data_1012ea78, Token,
                            data_10485ed8, data_10486e88, data_1012ea68, Token, data_10485ed0,
                            data_10486d38, data_1012ea58);

extern "C" bool fn_0279fd68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

typedef signed char s8;

typedef int s32;

extern "C" void fn_027bd778(void*);

extern "C" void fn_02e1cb18(void*, void*, void*);

extern "C" s32 data_104e4d50;

extern "C" s32 data_104e4d58;

namespace {
struct Object {
    char padding_0[0x1A8];
    s8 flag;
};
} // namespace

extern "C" void fn_027a06d8(void* object) {
    fn_02e1cb18(0, &data_104e4d50, 0);
    fn_02e1cb18(0, &data_104e4d58, 0);
    ((Object*)object)->flag = 0;
    fn_027bd778(object);
}

extern "C" bool fn_027a0834(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027a0840(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027a084c(void*) { return false; }

extern "C" bool fn_027a0854(void* p) { return true; }

extern "C" bool fn_027a085c(void* p) { return false; }

extern "C" bool fn_027a0864(void*) { return true; }

extern "C" int fn_027a0878(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_027a0880(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027a08a0(void*, const void*) { return false; }

extern "C" void fn_027a08a8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027a0908(void*) { return true; }
