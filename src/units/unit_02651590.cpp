#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101004ec[];

extern "C" void* fn_026512cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_101004ec;
    *(unsigned char*)((char*)storage + 32) = 1;
    return storage;
}

extern "C" bool fn_02651338(void* p) { return true; }

typedef int s32;

extern "C" void fn_0339bd18(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101004a0;

extern "C" s32 data_101004a8;

extern "C" void fn_02651340(void** object) {
    struct {
        const void* f8;
        const void* fC;
    } sp;

    sp.fC = &data_10263910;
    sp.f8 = &data_101004a8;
    fn_0339bd18(*object, &sp.f8);
    fn_037b8284(object, &data_101004a0, 0);
}

extern "C" void fn_0339bd38(void*, void*);

extern "C" s32 data_101004b4;

extern "C" s32 data_101004c0;

extern "C" void fn_026513d4(void** object) {
    struct {
        const void* f8;
        const void* fC;
    } sp;

    sp.fC = &data_10263910;
    sp.f8 = &data_101004c0;
    fn_0339bd38(*object, &sp.f8);
    fn_037b8284(object, &data_101004b4, 0);
}

extern "C" void fn_02651530(void*) {}

extern "C" int fn_02b74af0(void*);

extern "C" int fn_02b74b98(void*);

extern "C" unsigned char fn_02651534(void** object) {
    void* target = *object;
    int result = 1;
    if (fn_02b74b98(target) == 0 && fn_02b74af0(target) == 0) {
        result = 0;
    }
    return result;
}

extern "C" bool fn_026515e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026515f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026515fc(void*) { return false; }

extern "C" bool fn_02651604(void*) { return false; }

extern "C" bool fn_0265160c(void* p) { return true; }

extern "C" bool fn_02651614(void* p) { return false; }

extern "C" bool fn_0265161c(void* p) { return false; }

extern "C" bool fn_02651624(void*) { return true; }

extern "C" void fn_0265162c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0265163c(const void* object) {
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

extern "C" void* fn_02651644(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02651664(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0265166c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c1cc, data_1048c1d0, data_10100490, Token,
                            data_10485ed8, data_10486e88, data_10100480, Token, data_10485ed0,
                            data_10486d38, data_10100470);

extern "C" bool fn_02651678(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
