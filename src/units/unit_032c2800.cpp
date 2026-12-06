#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_032c1f74(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_032c1fc8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c1fd4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c1fe0(void* p) { return false; }

extern "C" bool fn_032c1fe8(void* p) { return false; }

extern "C" bool fn_032c1ff0(void* p) { return true; }

extern "C" bool fn_032c1ff8(void* p) { return false; }

extern "C" bool fn_032c2000(void* p) { return false; }

extern "C" bool fn_032c2008(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_032c2020(const void* object) {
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

extern "C" void* fn_032c2028(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032c2048(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_032c2050(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

typedef int s32;

typedef float f32;

extern "C" void fn_032c2130(void*);

namespace {
struct Source {
    char unknown_0[0x204];
    f32 x;
    char unknown_208[0xC];
    f32 y;
    char unknown_218[0xC];
    f32 z;
};
struct Object {
    Source* source;
    char unknown_4[0x30];
    f32 x;
    f32 y;
    f32 z;
    char unknown_40[0xC];
    s32 state;
};
} // namespace

extern "C" void fn_032c2238(void* instance) {
    Object* object = (Object*)instance;
    Source* source = object->source;

    object->x = source->x;
    object->y = source->y;
    object->z = source->z;
    fn_032c2130(object);
    object->state = 0;
}

extern "C" bool fn_032c26ec(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

extern "C" bool fn_032c2960(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_032c296c(void* p) { return false; }

extern "C" bool fn_032c2974(void* p) { return false; }

extern "C" bool fn_032c297c(void* p) { return true; }

extern "C" bool fn_032c2984(void* p) { return true; }

extern "C" bool fn_032c2990(void* p) { return false; }

extern "C" bool fn_032c2998(void* p) { return false; }

extern "C" bool fn_032c29a0(void* p) { return true; }

extern "C" int fn_032c29b8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_032c29c0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_032c29e0(void*, const void*) { return false; }

extern "C" void fn_032c29e8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d0a8, data_1048d0ac, data_102a7538, Token,
                            data_10485ed8, data_10486e88, data_102a7528, Token, data_10485ed0,
                            data_10486d38, data_102a7518);

extern "C" bool fn_032c29f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
