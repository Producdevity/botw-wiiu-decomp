#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_0280c3cc(void* object, unsigned flags);

extern "C" void fn_0280ad8c(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x3c);
        fn_0280c3cc(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_0280c420(void);

extern "C" int fn_0280b220(void* self) {
    char* object = (char*)self;
    if (fn_0280c420() == 0) {
        return 0;
    }
    *(char*)(object + 0x4C) = 0;
    return 1;
}

typedef int s32;

extern "C" void fn_0280c430(void*);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1013b400;

namespace {
struct Object {
    unsigned char unknown_0[0x24];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0280b620(void* object) {
    Registration registration;

    fn_0280c430(object);
    registration.second = &data_10263910;
    registration.first = &data_1013b400;
    fn_030ea164(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_0280b9a8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0280b9b4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0280b9c0(void* p) { return false; }

extern "C" bool fn_0280b9c8(void* p) { return false; }

extern "C" bool fn_0280b9d0(void* p) { return true; }

extern "C" bool fn_0280b9d8(void* p) { return false; }

extern "C" bool fn_0280b9e0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0280b9f8(const void* object) {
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

extern "C" void* fn_0280ba00(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0280ba20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0280ba28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_0280ba34(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048d0e8, data_1048d0ec, data_1013b308, Pointer,
                            data_1048d0e0, data_1048d0e4, data_1013b2b8, Pointer, data_1048d0d8,
                            data_1048d0dc, data_1013b2a8, Token, data_10485ed8, data_10486e88,
                            data_1013b298, Token, data_10485ed0, data_10486d38, data_1013b288);

extern "C" bool fn_0280ba3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
