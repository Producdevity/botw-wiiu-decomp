#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" int data_100de4f0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02557afc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02559dac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(64);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02557afc(storage, a);
    *(const void**)((char*)storage + 12) = &data_100de4f0;
    void* member = (char*)storage + 56;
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

extern "C" void fn_02557bbc(void* object, unsigned flags);

extern "C" void fn_02559e40(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02557bbc, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_02558070(void*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" s32 data_100de4e0;

namespace {
struct Object {
    char padding_38[0x38];
    char member;
};
} // namespace

extern "C" void fn_02559ea4(void* object) {
    struct {
        const void* first;
        const void* second;
    } registration;

    fn_02558070(object);
    registration.second = &data_10263910;
    registration.first = &data_100de4e0;
    fn_030e9fac(object, &((Object*)object)->member, &registration.first);
}

extern "C" bool fn_02559ef8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02559f04(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02559f10(void* p) { return false; }

extern "C" bool fn_02559f18(void* p) { return false; }

extern "C" bool fn_02559f20(void* p) { return true; }

extern "C" bool fn_02559f28(void* p) { return false; }

extern "C" bool fn_02559f30(void* p) { return false; }

extern "C" bool fn_02559f38(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_02559f50(const void* object) {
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

extern "C" void* fn_02559f58(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02559f78(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02559f80(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b900, data_1048b904, data_100de4d0, Pointer,
                            data_1048b8f0, data_1048b8f4, data_100de4c0, Pointer, data_10485ed8,
                            data_10486e88, data_100de4b0, Pointer, data_10485ed0, data_10486d38,
                            data_100de4a0);

extern "C" bool fn_02559f8c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" unsigned char data_100de668[];

extern "C" void* fn_0255a0b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = data_100de668;
    *(unsigned*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0255a120(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0255a174(void*, void*) { return true; }

extern "C" void fn_0255a1a8(void*) {}

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" unsigned char data_100de650[];

extern "C" void fn_0255a1ac(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100de650;
    }
    fn_030ea0cc(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104d08c0;

extern "C" float data_104d08c4;

extern "C" float data_104d08c8;

extern "C" unsigned data_104d08cc;

extern "C" const float data_100de660;

extern "C" const float data_100de664;

extern "C" void fn_0255a1ec() {
    data_104d08c0 = 0;
    data_104d08c4 = data_100de660;
    data_104d08c8 = data_100de664;
    data_104d08cc = 0x8004efu;
}

extern "C" bool fn_0255a22c(void*) { return false; }

extern "C" bool fn_0255a234(void*) { return false; }

extern "C" bool fn_0255a23c(void* p) { return true; }

extern "C" bool fn_0255a244(void* p) { return false; }

extern "C" bool fn_0255a24c(void* p) { return false; }

extern "C" bool fn_0255a254(void*) { return true; }

extern "C" void fn_0255a25c(void*) {}

extern "C" int fn_0255a26c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0255a274(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0255a294(void*, const void*) { return false; }

extern "C" void fn_0255a29c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
