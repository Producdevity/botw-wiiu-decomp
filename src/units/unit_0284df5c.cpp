#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"
#include "botw/lookup_payload.h"
#include "botw/lookup_copy.h"

extern "C" void fn_0284c94c(void* object, unsigned flags);

extern "C" void fn_0284c55c(void* object, unsigned flags) {
    teardown::destroy<fn_0284c94c, 0, 0>(object, flags);
}

extern "C" bool fn_0284c65c(void* p) { return false; }

extern "C" bool fn_0284c664(void* p) { return false; }

extern "C" bool fn_0284c66c(void* p) { return true; }

extern "C" bool fn_0284c674(void* p) { return false; }

extern "C" bool fn_0284c67c(void* p) { return false; }

extern "C" bool fn_0284c684(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0284c69c(const void* object) {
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

extern "C" void* fn_0284c6a4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284c6c4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0284c6cc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d630, data_1048d634, data_10145208, Pointer,
                            data_1048d628, data_1048d62c, data_101451f8, Pointer, data_10485ed8,
                            data_10486e88, data_101451e8, Pointer, data_10485ed0, data_10486d38,
                            data_101451d8);

extern "C" bool fn_0284c7a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" float fn_0284c89c(void* p) { return *(float*)(*(char**)((char*)p + 56) + 0); }

extern "C" float fn_0284c8a8(void* p) { return *(float*)(*(char**)((char*)p + 60) + 0); }

extern "C" float fn_0284c8b4(void* p) { return *(float*)(*(char**)((char*)p + 64) + 0); }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0284c94c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" unsigned char data_101453c8[];

extern "C" unsigned char data_101453d8[];

extern "C" unsigned char data_101453e8[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_0284ccec(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101453d8;
            key.string = (const char*)data_101453c8;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 32, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 36, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101453e8;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 40, last_ref);
}

extern "C" bool fn_0284cd80(void* p) { return false; }

extern "C" bool fn_0284cd88(void* p) { return false; }

extern "C" bool fn_0284cd90(void* p) { return true; }

extern "C" bool fn_0284cd98(void* p) { return false; }

extern "C" bool fn_0284cda0(void* p) { return false; }

extern "C" bool fn_0284cda8(void* p) { return true; }

extern "C" int fn_0284cdc0(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0284cdc8(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284cde8(void*, const void*) { return false; }

extern "C" void fn_0284cdf0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" const float data_101453c4;

extern "C" float fn_0284cf80(void* p) { return data_101453c4; }

extern "C" float fn_0284cf8c(void* p) { return data_101453c4; }

extern "C" float fn_0284cf98(void* p) { return data_101453c4; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0284d304(void*, const void*);

extern "C" unsigned char data_10145574[];

extern "C" void* fn_0284cfa4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0284d304(storage, a);
    *(const void**)((char*)storage + 12) = data_10145574;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_0284d378(void* object, unsigned flags);

extern "C" void fn_0284d010(void* object, unsigned flags) {
    teardown::destroy<fn_0284d378, 0, 0>(object, flags);
}

typedef int s32;

extern "C" void fn_0284d5a4(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" s32 data_10145560;

namespace {
struct Object {
    unsigned char padding_0[0x2C];
    unsigned char member[1];
};

struct Registration {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_0284d064(void* object) {
    Registration registration;

    fn_0284d5a4(object);
    registration.second = &data_10263910;
    registration.first = &data_10145560;
    fn_030e9b44(object, ((Object*)object)->member, &registration.first);
}

extern "C" bool fn_0284d0b8(void*) { return false; }

extern "C" bool fn_0284d0c0(void*) { return false; }

extern "C" bool fn_0284d0c8(void* p) { return true; }

extern "C" bool fn_0284d0d0(void* p) { return false; }

extern "C" bool fn_0284d0d8(void* p) { return false; }

extern "C" bool fn_0284d0e0(void*) { return true; }

extern "C" void fn_0284d0e8(void*) {}

extern "C" int fn_0284d0f8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0284d100(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284d120(void*, const void*) { return false; }

extern "C" void fn_0284d128(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" unsigned fn_0284d2f8(void* p) { return *(unsigned*)(*(char**)((char*)p + 44) + 0); }

extern "C" void fn_0284d378(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" int fn_0284d3cc(void* object) {
    *(int*)((char*)object + 40) = 0;
    return 1;
}

extern "C" unsigned char data_101456cc[];

extern "C" unsigned char data_101456dc[];

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0284d5a4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101456cc;
        fn_030e9b44(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101456dc;
    }
    fn_030e9b44(self, (char*)self + 36, &key);
}

extern "C" bool fn_0284d688(void* p) { return false; }

extern "C" bool fn_0284d690(void* p) { return false; }

extern "C" bool fn_0284d698(void* p) { return true; }

extern "C" bool fn_0284d6a0(void* p) { return false; }

extern "C" bool fn_0284d6a8(void* p) { return false; }

extern "C" bool fn_0284d6b0(void* p) { return true; }

extern "C" int fn_0284d6c8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0284d6d0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284d6f0(void*, const void*) { return false; }

extern "C" void fn_0284d6f8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_0284d888(void* p) { return false; }

extern "C" bool fn_0284dfb0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0284dff4(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_0284e168(void* p) { return false; }

extern "C" bool fn_0284e170(void* p) { return false; }

extern "C" bool fn_0284e178(void* p) { return true; }

extern "C" bool fn_0284e180(void* p) { return true; }

extern "C" bool fn_0284e188(void* p) { return false; }

extern "C" bool fn_0284e190(void* p) { return false; }

extern "C" bool fn_0284e198(void* p) { return true; }

extern "C" int fn_0284e48c(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

extern "C" void* fn_0284e494(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0284e4b4(void*, const void*) { return false; }

extern "C" void fn_0284e4bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }
