#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_026a7f3c(void* object, unsigned flags);

extern "C" void fn_0264d780(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x90);
        fn_026a7f3c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef signed char s8;

extern "C" void fn_026a82ac(void*);

extern "C" void fn_0317be7c(void*);

namespace {
struct Owner {
    unsigned char unknown_0[0x38C];
    void* component;
};

struct Object {
    Owner* owner;
    unsigned char unknown_4[0x68];
    s8 active;
};
} // namespace

extern "C" void fn_0264dd54(void* object_ptr) {
    Object* object = (Object*)object_ptr;
    fn_026a82ac(object);
    void* component = object->owner->component;
    if (component != 0) {
        fn_0317be7c(component);
    }
    object->active = 0;
}

typedef int s32;

struct HeroSoulGiftRoot;

extern "C" void fn_026a82cc(HeroSoulGiftRoot*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100ffd70;

extern "C" void fn_0264dd9c(void* object) {
    struct {
        const void* string;
        const void* vtable;
    } name;

    fn_026a82cc((HeroSoulGiftRoot*)object);
    name.vtable = &data_10263910;
    name.string = &data_100ffd70;
    fn_030e9be0(object, (char*)object + 0x64, &name.string);
}

extern "C" unsigned char fn_0264deb4(void* p) { return *((unsigned char*)p + 108); }

extern "C" bool fn_0264e118(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0264e124(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0264e130(void* p) { return false; }

extern "C" bool fn_0264e138(void* p) { return false; }

extern "C" bool fn_0264e140(void* p) { return true; }

extern "C" bool fn_0264e148(void* p) { return false; }

extern "C" bool fn_0264e150(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0264e168(const void* object) {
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

extern "C" void* fn_0264e170(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0264e190(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0264e198(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c1b8, data_1048c1bc, data_100ffd30, Pointer,
                            data_1048c1b0, data_1048c1b4, data_100ffce0, Pointer, data_10485ed8,
                            data_10486e88, data_100ffcd0, Pointer, data_10485ed0, data_10486d38,
                            data_100ffcc0);

extern "C" bool fn_0264e1a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
