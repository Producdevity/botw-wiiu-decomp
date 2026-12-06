#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0291c5c0(void* object, unsigned flags);

extern "C" void fn_0291d100(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x30);
        fn_0378da14(static_cast<unsigned char*>(object) + 0x24);
        fn_0291c5c0(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_0291cbe0(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1016544c;

namespace {
struct Fn0291d7ecSelf {
    char unknown_0[0x20];
    char member_20[1];
};

struct Fn0291d7ecSelf2 {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0291d7ec(void* object) {
    Fn0291d7ecSelf2 pair;

    fn_0291cbe0(object);
    pair.second = &data_10263910;
    pair.first = &data_1016544c;
    fn_030e9be0(object, static_cast<Fn0291d7ecSelf*>(object)->member_20, &pair.first);
}

extern "C" bool fn_0291db74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0291db80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0291db8c(void* p) { return false; }

extern "C" bool fn_0291db94(void* p) { return false; }

extern "C" bool fn_0291db9c(void* p) { return true; }

extern "C" bool fn_0291dba4(void* p) { return false; }

extern "C" bool fn_0291dbac(void* p) { return false; }

extern "C" bool fn_0291dbb4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0291dbcc(const void* object) {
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
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_0291dbd4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0291dbf4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0291dbfc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048de5c, data_1048de60, data_101653e8, Pointer,
                            data_1048de54, data_1048de58, data_101653c8, Pointer, data_10485ed8,
                            data_10486e88, data_101653b8, Pointer, data_10485ed0, data_10486d38,
                            data_101653a8);

extern "C" bool fn_0291dc08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
