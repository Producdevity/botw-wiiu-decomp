#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_026e0e14(const unsigned char*) { return false; }

typedef int s32;

namespace {
struct Object {
    void* owner;
    char unknown_4[0x304];
    s32 handle;
    char list[1];
};
} // namespace

extern "C" void fn_025c6c00(void*);

extern "C" void fn_0294f828(void*, void*);

extern "C" void fn_034cc350(int);

extern "C" void fn_026e1bf0(void* self) {
    Object* object = (Object*)self;
    s32 handle = object->handle;
    if (handle != 0) {
        fn_034cc350(handle);
        object->handle = 0;
    }
    fn_0294f828(object->owner, object->list);
    fn_025c6c00(self);
}

extern "C" unsigned char data_101163b4[];

extern "C" unsigned char data_101163cc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_025c6c6c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_026e1c44(void* self) {
    SafeString key;
    if (true) {
        fn_025c6c6c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101163b4;
        fn_030e9be0(self, (char*)self + 676, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101163cc;
    }
    fn_030ea0cc(self, (char*)self + 680, &key);
}

extern "C" bool fn_026e2520(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_026e2694(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026e26a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026e26ac(void* p) { return false; }

extern "C" bool fn_026e26b4(void* p) { return false; }

extern "C" bool fn_026e26bc(void* p) { return true; }

extern "C" bool fn_026e26c4(void* p) { return false; }

extern "C" bool fn_026e26cc(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_026e2830(const void* object) {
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

extern "C" void* fn_026e2838(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026e2858(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026e2860(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026e2870(void* p) { return true; }

extern "C" int fn_026e2878(void* p) { return 9; }

extern "C" bool fn_026e2880(void* p) { return false; }

extern "C" bool fn_026e288c(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c778, data_1048c77c, data_1011632c, Pointer,
                            data_1048b490, data_1048b494, data_101162c4, Pointer, data_10485ed8,
                            data_10486e88, data_101162b4, Pointer, data_10485ed0, data_10486d38,
                            data_101162a4);

extern "C" bool fn_026e2894(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
