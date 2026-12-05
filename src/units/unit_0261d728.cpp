#include "botw/virtual_child_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0261d360(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_0261d39c(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02596418(void*, const void*);

extern "C" unsigned char data_100f86f0[];

extern "C" void* fn_0261d3d8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(80);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02596418(storage, a);
    *(const void**)((char*)storage + 12) = data_100f86f0;
    *(unsigned*)((char*)storage + 76) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0261d444(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0261d498(void*, void*) { return true; }

typedef int s32;

extern "C" void fn_025964c4(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_100f86bc;

namespace {
struct Object {
    char padding_4C[0x4C];
    char member;
};
} // namespace

extern "C" void fn_0261d4ac(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_025964c4(object);
    registration.second = &data_10263910;
    registration.first = &data_100f86bc;
    fn_030e9be0(object, &((Object*)object)->member, &registration.first);
}

typedef unsigned char u8;

extern "C" int fn_025978cc(void*);

extern "C" int fn_0261d500(void*);

extern "C" u8 fn_0261d56c(void* object) {
    s32 result = 1;
    if ((fn_0261d500(object) == 0) && (fn_025978cc(object) == 0)) {
        result = 0;
    }
    return result;
}

extern "C" bool fn_0261d950(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0261d95c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0261d968(void*) { return false; }

extern "C" bool fn_0261d970(void*) { return false; }

extern "C" bool fn_0261d978(void* p) { return true; }

extern "C" bool fn_0261d980(void* p) { return false; }

extern "C" bool fn_0261d988(void* p) { return false; }

extern "C" bool fn_0261d990(void*) { return true; }

extern "C" void fn_0261d998(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0261d9a8(const void* object) {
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

extern "C" void* fn_0261d9b0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0261d9d0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0261d9d8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0261d9e4(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_0261da20(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_0261da28(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bfec, data_1048bff0, data_100f867c, Pointer,
                            data_1048b288, data_1048b284, data_100f865c, Pointer, data_10485ed8,
                            data_10486e88, data_100f864c, Pointer, data_10485ed0, data_10486d38,
                            data_100f863c);

extern "C" bool fn_0261da5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
