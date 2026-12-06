#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025d0b50(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x2c);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_025d0bac(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_025cf2b0(void*);

extern "C" f32 data_100eede4;

namespace {
struct OwnerVtable {
    void* unknown_0[187];
    s32 (*setValue)(void*, s32, f32);
};

struct Owner {
    unsigned char unknown_0[0xE8];
    const OwnerVtable* vtable;
};
} // namespace

extern "C" void fn_025d0e04(void** object_slot) {
    fn_025cf2b0(object_slot);
    Owner* owner = (Owner*)*object_slot;
    owner->vtable->setValue(owner, 0, data_100eede4);
}

extern "C" bool fn_025d11e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_025d1228(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_025d1234(void* p) { return false; }

extern "C" bool fn_025d123c(void* p) { return false; }

extern "C" bool fn_025d1244(void* p) { return true; }

extern "C" bool fn_025d124c(void* p) { return false; }

extern "C" bool fn_025d1254(void* p) { return false; }

extern "C" bool fn_025d125c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025d1404(const void* object) {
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

extern "C" void* fn_025d140c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025d142c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025d1434(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048bdac, data_1048bdb0, data_100eedd4, Pointer,
                            data_1048bda4, data_1048bda8, data_100eedb4, Pointer, data_10485ed8,
                            data_10486e88, data_100eeda4, Pointer, data_10485ed0, data_10486d38,
                            data_100eed94);

extern "C" bool fn_025d14e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
