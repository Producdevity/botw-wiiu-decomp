#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_102d4410;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_037b7cf0(void* storage, const void* source);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0350f9e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_037b7cf0(storage, a);
    *(const void**)((char*)storage + 12) = &data_102d4410;
    *(int*)((char*)storage + 32) = 0;
    void* field = (char*)storage + 32;
    void* member = (char*)field + 4;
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

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0350fa80(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_037b7d90, 0, 0>(object, release_flags);
}

extern "C" bool fn_0350fad4(void* p) { return true; }

extern "C" unsigned char data_102d43f8[];

extern "C" unsigned char data_102d43f0[];

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_030e9fac(void*, void*, void*);

extern "C" void fn_0350fc14(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102d43f8;
        fn_030ea0cc(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102d43f0;
    }
    fn_030e9fac(self, (char*)self + 36, &key);
}

extern "C" bool fn_0350fd94(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0350fda0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0350fdac(void* p) { return false; }

extern "C" bool fn_0350fdb4(void* p) { return false; }

extern "C" bool fn_0350fdbc(void* p) { return true; }

extern "C" bool fn_0350fdc4(void* p) { return false; }

extern "C" bool fn_0350fdcc(void* p) { return false; }

extern "C" bool fn_0350fdd4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_0350fdec(const void* object) {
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

extern "C" void* fn_0350fdf4(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0350fe14(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0350fe1c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490250, data_104940e8, data_102d43b0, Token,
                            data_10485ed8, data_10486e88, data_102d43a0, Token, data_10485ed0,
                            data_10486d38, data_102d4390);

extern "C" bool fn_0350fe28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_0350ffc8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0350ffdc(void* p) { return true; }

extern "C" unsigned char data_102d4588[];

extern "C" unsigned char data_102d4594[];

extern "C" unsigned char data_102d4580[];

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_035102f8(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_102d4594;
            key.string = (const char*)data_102d4588;
            key_ref = &key;
            fn_030ff7a8(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff740(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_102d4580;
    }
    last_ref = key_ref;
    fn_030ff740(self, (char*)self + 32, last_ref);
}
