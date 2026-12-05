#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02920fac(void*, const void*);

extern "C" unsigned char data_100d0ff4[];

extern "C" void* fn_025001e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02920fac(storage, a);
    *(const void**)((char*)storage + 12) = data_100d0ff4;
    *(unsigned char*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_02921018(void* object, unsigned flags);

extern "C" void fn_02500250(void* object, unsigned flags) {
    teardown::destroy<fn_02921018, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0292107c(void*);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100d0fd8;

namespace {
struct Object {
    char padding_2C[0x2C];
    char member;
};
} // namespace

extern "C" void fn_02500394(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_0292107c(object);
    registration.second = &data_10263910;
    registration.first = &data_100d0fd8;
    fn_030ea23c(object, &((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104cda68;

extern "C" float data_104cda6c;

extern "C" float data_104cda70;

extern "C" unsigned data_104cda74;

extern "C" const float data_100d0fec;

extern "C" const float data_100d0ff0;

extern "C" void fn_025003e8() {
    data_104cda68 = 0;
    data_104cda6c = data_100d0fec;
    data_104cda70 = data_100d0ff0;
    data_104cda74 = 0x8004efu;
}

extern "C" bool fn_02500428(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02500434(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02500440(void*) { return false; }

extern "C" bool fn_02500448(void*) { return false; }

extern "C" bool fn_02500450(void* p) { return true; }

extern "C" bool fn_02500458(void* p) { return false; }

extern "C" bool fn_02500460(void* p) { return false; }

extern "C" bool fn_02500468(void*) { return true; }

extern "C" void fn_02500470(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02500480(const void* object) {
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

extern "C" void* fn_02500488(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025004a8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025004b0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b4f0, data_1048b4f4, data_100d0fb4, Pointer,
                            data_1048b4e8, data_1048b4ec, data_100d0fa4, Pointer, data_1048b4e0,
                            data_1048b4e4, data_100d0f94, Token, data_10485ed8, data_10486e88,
                            data_100d0f84, Token, data_10485ed0, data_10486d38, data_100d0f74);

extern "C" bool fn_025004c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
