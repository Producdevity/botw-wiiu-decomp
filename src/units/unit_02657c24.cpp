#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_028e7f84(void* object, unsigned flags);

extern "C" void fn_026572dc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_028e7f84, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_101015e8[];

extern "C" unsigned char data_101015dc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_028e85b4(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02657a70(void* self) {
    SafeString key;
    if (true) {
        fn_028e85b4(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101015e8;
        fn_030e9be0(self, (char*)self + 60, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101015dc;
    }
    fn_030e9aa8(self, (char*)self + 64, &key);
}

typedef int s32;

extern "C" void fn_0317f700(void*, int);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" s32 data_101015f8;

namespace {
struct Owner {
    unsigned char unknown_0[0x38C];
    void* effect;
};
} // namespace

extern "C" void fn_02657aec(void** object) {
    void* effect;

    effect = (static_cast<Owner*>(*object))->effect;
    if (effect != 0) {
        fn_0317f700(effect, 0);
    }
    fn_037b8284(object, &data_101015f8, 0);
}

extern "C" bool fn_02657f88(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02657f94(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02657fa0(void* p) { return false; }

extern "C" bool fn_02657fa8(void* p) { return false; }

extern "C" bool fn_02657fb0(void* p) { return true; }

extern "C" bool fn_02657fb8(void* p) { return false; }

extern "C" bool fn_02657fc0(void* p) { return false; }

extern "C" bool fn_02657fc8(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02657fe0(const void* object) {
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

extern "C" void* fn_02657fe8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02658008(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02658010(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0265815c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c220, data_1048c224, data_10101500, Pointer,
                            data_1048c218, data_1048c21c, data_101014f0, Pointer, data_10485ed8,
                            data_10486e88, data_101014e0, Pointer, data_10485ed0, data_10486d38,
                            data_101014d0);

extern "C" bool fn_02658164(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
