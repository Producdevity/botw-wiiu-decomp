#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_025fb3c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_025fb584(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x2c);
        fn_037b7d90(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_025fb5e0(void* p) { return true; }

typedef int s32;

extern "C" void fn_02950880(int);

extern "C" void fn_02b38a6c(void*, void*, int);

extern "C" bool fn_0378da88(void*);

namespace {
struct Object {
    s32 handle;
    char unknown_4[0x28];
    char source[0x20];
    char destination[1];
};
} // namespace

extern "C" void fn_025fc3d4(s32* object) {
    Object* view = (Object*)object;
    if (fn_0378da88(view->source) != 0) {
        fn_02b38a6c(view->destination, view->source, 1);
    }
    fn_02950880(*object);
}

extern "C" unsigned char data_100f3aac[];

extern "C" unsigned char data_100f3ab8[];

extern "C" unsigned char data_100f3ac4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_025fc424(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_100f3ab8;
            key.string = (const char*)data_100f3aac;
            key_ref = &key;
            fn_030e9b44(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100f3ac4;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_025fc6e0(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_025fc854(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_025fc860(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_025fc86c(void* p) { return false; }

extern "C" bool fn_025fc874(void* p) { return false; }

extern "C" bool fn_025fc87c(void* p) { return true; }

extern "C" bool fn_025fc884(void* p) { return false; }

extern "C" bool fn_025fc88c(void* p) { return false; }

extern "C" bool fn_025fc894(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_025fc9f8(const void* object) {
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

extern "C" void* fn_025fca00(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_025fca20(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_025fca28(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048be98, data_1048be94, data_100f3970, Token,
                            data_10485ed8, data_10486e88, data_100f3960, Token, data_10485ed0,
                            data_10486d38, data_100f3950);

extern "C" bool fn_025fca34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
