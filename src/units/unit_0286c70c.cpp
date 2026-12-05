#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_10149dd4[];

extern "C" void* fn_0286bd6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_10149dd4;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0286bdd0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0286be24(void*, void*) { return true; }

typedef int s32;

extern "C" void fn_0339a0c4(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_10149d60;

extern "C" void fn_0286be5c(void** object) {
    fn_0339a0c4(*object);
    fn_037b8284(object, &data_10149d60, 0);
}

extern "C" s32 data_10149d6c;

extern "C" void fn_0286bea0(void** object) {
    fn_0339a0c4(*object);
    fn_037b8284(object, &data_10149d6c, 0);
}

extern "C" void fn_0339a080(void*);

extern "C" s32 data_10149d94;

extern "C" void fn_0286c4bc(void** object) {
    fn_0339a080(*object);
    fn_037b8284(object, &data_10149d94, 0);
}

extern "C" void fn_0286c704(void*) {}

extern "C" bool fn_0286c934(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0286c940(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0286c94c(void*) { return false; }

extern "C" bool fn_0286c954(void*) { return false; }

extern "C" bool fn_0286c95c(void* p) { return true; }

extern "C" bool fn_0286c964(void* p) { return false; }

extern "C" bool fn_0286c96c(void* p) { return false; }

extern "C" bool fn_0286c974(void*) { return true; }

extern "C" void fn_0286c97c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0286c98c(const void* object) {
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

extern "C" void* fn_0286c994(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0286c9b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0286c9bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d790, data_1048d794, data_10149d20, Token,
                            data_10485ed8, data_10486e88, data_10149d10, Token, data_10485ed0,
                            data_10486d38, data_10149d00);

extern "C" bool fn_0286c9c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
