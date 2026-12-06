#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1013599c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0275666c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_027e3518(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0275666c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1013599c;
    void* member = (char*)storage + 116;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

typedef int s32;

extern "C" void fn_02756a20(void*);

namespace {
struct Target {
    char unknown_0[0xC];
    void* const* vtable;
};
struct Object {
    char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_027e3758(void* object) {
    fn_02756a20(object);
    void* target = ((void* (*)(void*))((Object*)object)->vtable[53])(object);
    ((s32 (*)())((Target*)target)->vtable[13])();
}

extern "C" bool fn_027e3af0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027e3afc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027e3b08(void* p) { return false; }

extern "C" bool fn_027e3b10(void* p) { return false; }

extern "C" bool fn_027e3b18(void* p) { return true; }

extern "C" bool fn_027e3b20(void* p) { return false; }

extern "C" bool fn_027e3b28(void* p) { return false; }

extern "C" bool fn_027e3b30(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027e3b48(const void* object) {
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

extern "C" void* fn_027e3b50(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027e3b70(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e3b78(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_027e3b84(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_027e3bc0(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_027e3bc8(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048cf84, data_1048cf88, data_10135938, Pointer,
                            data_1048cba0, data_1048cba4, data_10135928, Pointer, data_1048b288,
                            data_1048b284, data_10135908, Token, data_10485ed8, data_10486e88,
                            data_101358f8, Token, data_10485ed0, data_10486d38, data_101358e8);

extern "C" bool fn_027e3c00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
