#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

struct Prefix_028a410c {
    unsigned char unknown_0[40];
};
struct Tail_028a410c {
    unsigned char unknown_00[4];
    unsigned char handle[12];
};
struct Opaque_028a410c : Prefix_028a410c, Tail_028a410c {};
extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028a410c(Opaque_028a410c* object, unsigned flags) {
    if (object) {
        Tail_028a410c& tail = *object;
        if (&tail)
            fn_0378da14(object->handle);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_028a4170(void* object) {
    *(char**)(*(char**)((char*)object + 36)) = (char*)object + 40;
    return 1;
}

extern "C" unsigned char data_10153a00[];

extern "C" unsigned char data_10153a0c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_028a460c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10153a00;
        fn_030e9be0(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10153a0c;
    }
    fn_030ea284(self, (char*)self + 36, &key);
}

extern "C" bool fn_028a47e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028a47ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028a47f8(void* p) { return false; }

extern "C" bool fn_028a4800(void* p) { return false; }

extern "C" bool fn_028a4808(void* p) { return true; }

extern "C" bool fn_028a4810(void* p) { return false; }

extern "C" bool fn_028a4818(void* p) { return false; }

extern "C" bool fn_028a4820(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_028a4838(const void* object) {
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

extern "C" void* fn_028a4840(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028a4860(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028a4868(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain, Pointer, data_10487c48, data_10487c4c, data_101539a8,
                                    Pointer, data_10487c50, data_10487c54, data_101539b8, Pointer,
                                    data_10485ecc, data_10487120, data_10153938);

extern "C" bool fn_028a48ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_028a49a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_0378da14(receiver + 4);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}
