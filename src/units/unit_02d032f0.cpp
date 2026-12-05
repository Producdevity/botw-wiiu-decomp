#include "botw/teardown.h"
#include "botw/virtual_child_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02d030d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_02d03124(void*, void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_101ded68[];

extern "C" void* fn_02d0312c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_037b7cf0(storage, arg);
    *(const void**)((char*)storage + 12) = data_101ded68;
    return storage;
}

extern "C" bool fn_02d03190(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_44();
}

extern "C" bool fn_02d031cc(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_36();
}

extern "C" bool fn_02d03208(const void* object) {
    const virtual_child_forwarding::Receiver* self =
        static_cast<const virtual_child_forwarding::Receiver*>(object);
    return self->get_next()->test_slot_52();
}

typedef unsigned short u16;

typedef int s32;

typedef unsigned int u32;

extern "C" int fn_037b7cac(void*);

extern "C" void fn_037b7e9c(void*, unsigned int, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_101ded30;

extern "C" s32 data_101ded40;

namespace {
typedef s32 (*QueryFn)(void*);

struct Owner {
    char padding_0[0xE8];
    void* const* vtable;
};

struct Object {
    Owner* owner;
    char padding_4[0x10];
    u16 id;
};
} // namespace

extern "C" void fn_02d03244(void* object) {
    if (fn_037b7cac(object) != 0) {
        fn_037b7e9c(object, (u32)((Object*)object)->id, 0);
        return;
    }
    Owner* owner = ((Object*)object)->owner;
    if (((QueryFn)owner->vtable[389])(owner) != 0) {
        fn_037b8284(object, &data_101ded30, 0);
        return;
    }
    fn_037b8284(object, &data_101ded40, 0);
}

extern "C" bool fn_02d03518(void*) { return false; }

extern "C" bool fn_02d03520(void*) { return false; }

extern "C" bool fn_02d03528(void* p) { return true; }

extern "C" void fn_02d03530(void*) {}

extern "C" bool fn_02d03534(void* p) { return false; }

extern "C" bool fn_02d0353c(void* p) { return false; }

extern "C" bool fn_02d03544(void*) { return true; }

extern "C" void fn_02d0354c(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02d0355c(const void* object) {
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

extern "C" void* fn_02d03564(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02d03584(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02d0358c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104901f8, data_104911a0, data_101ded20, Token,
                            data_10485ed8, data_10486e88, data_101ded10, Token, data_10485ed0,
                            data_10486d38, data_101ded00);

extern "C" bool fn_02d03598(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
