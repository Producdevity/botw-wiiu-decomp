#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_026ee320(void* object, unsigned flags);

extern "C" void fn_026f1f28(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_026ee320, 0, 0>(object, release_flags);
}

typedef signed char s8;

typedef int s32;

namespace {
struct VirtualObject {
    char unknown_0[0x1C];
    void** vtable;
};

struct Object {
    void* owner;
    char unknown_4[0x88];
    s8 flag;
};
} // namespace

struct Owner;

extern "C" void* fn_02b62bc8(void*);

extern "C" void fn_026f2360(void* self) {
    Object* object = (Object*)self;
    VirtualObject* target = (VirtualObject*)fn_02b62bc8((struct Owner*)object->owner);
    s32 kind;
    if (target != 0 && ((kind = ((s32 (*)())target->vtable[17])(), kind == 0x1F) || kind == 0x1E)) {
        object->flag = 1;
    }
}

extern "C" void fn_0383e968(void*, int, int, int);

extern "C" void fn_026ef160(void*);

extern "C" char data_10119148[];

extern "C" void fn_026f2a58(char* self) {
    if (self[0x8C] == 0) {
        fn_0383e968(*(void**)self, (int)data_10119148, 2, (int)(self + 0x94));
    }
    if (self[0xA4] != 0) {
        fn_026ef160(self);
    }
}

extern "C" unsigned char data_10119150[];

extern "C" unsigned char data_10119158[];

extern "C" unsigned char data_10119170[];

extern "C" unsigned char data_10119188[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_026ef164(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_030ea0cc(void*, void*, void*);

struct Fn026f2ab8Self {
    unsigned char unknown_0[124];
    void* params[4];
};

extern "C" void fn_026f2ab8(Fn026f2ab8Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_026ef164(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10119150;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10119158;
    }
    if (true) {
        fn_030e9ff4(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10119170;
    }
    if (true) {
        fn_030e9ff4(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10119188;
    }
    fn_030ea0cc(self, &self->params[3], k);
}

extern "C" bool fn_026f2da0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026f2dac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026f2db8(void* p) { return false; }

extern "C" bool fn_026f2dc0(void* p) { return false; }

extern "C" bool fn_026f2dc8(void* p) { return true; }

extern "C" bool fn_026f2dd0(void* p) { return false; }

extern "C" bool fn_026f2dd8(void* p) { return false; }

extern "C" bool fn_026f2de0(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026f2df8(const void* object) {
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

extern "C" void* fn_026f2e00(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026f2e20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026f2e28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c820, data_1048c81c, data_101190e0, Pointer,
                            data_1048c710, data_1048c714, data_101190d0, Pointer, data_10485ed8,
                            data_10486e88, data_101190c0, Pointer, data_10485ed0, data_10486d38,
                            data_101190b0);

extern "C" bool fn_026f2e3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
