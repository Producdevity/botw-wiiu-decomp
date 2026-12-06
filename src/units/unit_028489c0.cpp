#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0284bb90(void*, const void*);

extern "C" unsigned char data_101446dc[];

extern "C" void* fn_02848830(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0284bb90(storage, a);
    *(const void**)((char*)storage + 12) = data_101446dc;
    *(unsigned*)((char*)storage + 120) = 0;
    return storage;
}

extern "C" void fn_0284bc1c(void* object, unsigned flags);

extern "C" void fn_0284889c(void* object, unsigned flags) {
    teardown::destroy<fn_0284bc1c, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0284bf68(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101446c8;

namespace {
struct Object {
    unsigned char unknown_0[0x78];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02848900(void* object) {
    Registration registration;

    fn_0284bf68(object);
    registration.second = &data_10263910;
    registration.first = &data_101446c8;
    fn_030e9b44(object, ((Object*)object)->member, &registration.first);
}

extern "C" unsigned data_104e9458;

extern "C" float data_104e945c;

extern "C" float data_104e9460;

extern "C" unsigned data_104e9464;

extern "C" const float data_101446d4;

extern "C" const float data_101446d8;

extern "C" void fn_028489c0() {
    data_104e9458 = 0;
    data_104e945c = data_101446d4;
    data_104e9460 = data_101446d8;
    data_104e9464 = 0x8004efu;
}

extern "C" bool fn_02848a00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02848a0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02848a18(void*) { return false; }

extern "C" bool fn_02848a20(void*) { return false; }

extern "C" bool fn_02848a28(void* p) { return true; }

extern "C" bool fn_02848a30(void* p) { return false; }

extern "C" bool fn_02848a38(void* p) { return false; }

extern "C" bool fn_02848a40(void*) { return true; }

extern "C" void fn_02848a48(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02848a58(const void* object) {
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

extern "C" void* fn_02848a60(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02848a80(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02848a88(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d608, data_1048d60c, data_101446b8, Pointer,
                            data_1048c368, data_1048c36c, data_101446a8, Pointer, data_10486e8c,
                            data_10486e90, data_10144698, Token, data_10485ed8, data_10486e88,
                            data_10144688, Token, data_10485ed0, data_10486d38, data_10144678);

extern "C" bool fn_02848a9c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
