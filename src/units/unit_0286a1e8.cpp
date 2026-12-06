#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02868650(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02868880(void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_10149678;

namespace {
const s32 kFlagMask = 0x10000;

struct Owner {
    unsigned char unknown_0[0x364];
    s32 flags;
};
} // namespace

extern "C" void fn_02868914(void** object_slot) {
    fn_02868880(object_slot);
    Owner* owner = (Owner*)*object_slot;
    owner->flags = (s32)(owner->flags & ~kFlagMask);
    fn_037b8284(object_slot, &data_10149678, 0);
}

extern "C" void fn_02868b0c(void*);

extern "C" int data_101496b4;

namespace {
struct Object {
    char unknown_0[0x21];
    char flag_21;
};
} // namespace

extern "C" void fn_02868ca8(void* self) {
    Object* object = (Object*)self;
    object->flag_21 = 0;
    fn_02868b0c(self);
    fn_037b8284(self, &data_101496b4, 0);
}

extern "C" bool fn_0286a53c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0286a548(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0286a554(void* p) { return false; }

extern "C" bool fn_0286a55c(void* p) { return false; }

extern "C" bool fn_0286a564(void* p) { return true; }

extern "C" bool fn_0286a56c(void* p) { return false; }

extern "C" bool fn_0286a574(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0286a58c(const void* object) {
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

extern "C" void* fn_0286a594(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0286a5b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0286a5bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d77c, data_1048d778, data_101495ec, Token,
                            data_10485ed8, data_10486e88, data_101495dc, Token, data_10485ed0,
                            data_10486d38, data_101495cc);

extern "C" bool fn_0286a5c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
