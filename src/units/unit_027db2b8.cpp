#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_025a0360(void*, const void*);

extern "C" unsigned char data_10134558[];

extern "C" void* fn_027daf30(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_025a0360(storage, a);
    *(const void**)((char*)storage + 12) = data_10134558;
    *(unsigned*)((char*)storage + 60) = 0;
    *(unsigned*)((char*)storage + 64) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027dafa0(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027daff4(void*, void*) { return true; }

extern "C" unsigned char data_10134514[];

extern "C" unsigned char data_10134528[];

extern "C" const unsigned char data_10263910;

struct EnemyDefaultReaction;

extern "C" void fn_025a1c34(EnemyDefaultReaction*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_027db008(void* self) {
    SafeString key;
    if (true) {
        fn_025a1c34((EnemyDefaultReaction*)self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134514;
        fn_030e9d18(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134528;
    }
    fn_030ea284(self, (char*)self + 64, &key);
}

extern "C" void fn_027db084(void* object);

extern "C" void fn_025a1f40(void* object, void* other);

extern "C" void fn_027db21c(void* object, void* other) {
    fn_027db084(object);
    fn_025a1f40(object, other);
}

typedef unsigned char u8;

extern "C" void fn_025a1ed0(void*, void*);

extern "C" void fn_027db084(void*);

namespace {
struct Object {
    char padding_0[0x3C];
    u8* flag;
};
} // namespace

extern "C" void fn_027db260(void* object, void* other) {
    if (*((Object*)object)->flag != 0) {
        fn_027db084(object);
    }
    fn_025a1ed0(object, other);
}

extern "C" unsigned data_104e54a4;

extern "C" float data_104e54a8;

extern "C" float data_104e54ac;

extern "C" unsigned data_104e54b0;

extern "C" const float data_10134550;

extern "C" const float data_10134554;

extern "C" void fn_027db2b8() {
    data_104e54a4 = 0;
    data_104e54a8 = data_10134550;
    data_104e54ac = data_10134554;
    data_104e54b0 = 0x8004efu;
}

extern "C" bool fn_027db2f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027db304(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027db310(void*) { return false; }

extern "C" bool fn_027db318(void*) { return false; }

extern "C" bool fn_027db320(void* p) { return true; }

extern "C" bool fn_027db328(void* p) { return false; }

extern "C" bool fn_027db330(void* p) { return false; }

extern "C" bool fn_027db338(void*) { return true; }

extern "C" void fn_027db340(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027db350(const void* object) {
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

extern "C" void* fn_027db358(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027db378(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027db380(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027db38c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cf38, data_1048cf3c, data_10134504, Pointer,
                            data_1048b1d4, data_1048b1d8, data_101344e4, Pointer, data_10485ed8,
                            data_10486e88, data_101344d4, Pointer, data_10485ed0, data_10486d38,
                            data_101344c4);

extern "C" bool fn_027db394(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
