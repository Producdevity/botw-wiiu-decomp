#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0272d584(void*, const void*);

extern "C" unsigned char data_1015e6e8[];

extern "C" void* fn_028fb02c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0272d584(storage, a);
    *(const void**)((char*)storage + 12) = data_1015e6e8;
    *(unsigned*)((char*)storage + 96) = 0;
    *(unsigned*)((char*)storage + 100) = 0;
    return storage;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_028fb09c_2c {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_028fb09c {
    unsigned char unknown_0[44];
    Opaque_028fb09c_2c member_2c;
};

extern "C" void fn_028fb09c(Opaque_028fb09c* self, unsigned flags) {
    if (self) {
        if (&self->member_2c) {
            self->member_2c.release();
        }
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_028fb134(void*, void*) { return true; }

extern "C" unsigned char data_1015e6c8[];

extern "C" unsigned char data_1015e6d4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0272e224(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_028fb648(void* self) {
    SafeString key;
    if (true) {
        fn_0272e224(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015e6c8;
        fn_030e9be0(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1015e6d4;
    }
    fn_030e9c7c(self, (char*)self + 100, &key);
}

extern "C" bool fn_028fb824(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028fb830(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028fb83c(void*) { return false; }

extern "C" bool fn_028fb844(void*) { return false; }

extern "C" bool fn_028fb84c(void* p) { return true; }

extern "C" bool fn_028fb854(void* p) { return false; }

extern "C" bool fn_028fb85c(void*) { return true; }

extern "C" void fn_028fb864(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_028fb874(const void* object) {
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

extern "C" void* fn_028fb87c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_028fb89c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028fb8a4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048dc70, data_1048dc6c, data_1015e668, Pointer,
                            data_1048ca3c, data_1048ca38, data_1015e658, Pointer, data_10485ed8,
                            data_10486e88, data_1015e648, Pointer, data_10485ed0, data_10486d38,
                            data_1015e638);

extern "C" bool fn_028fb8b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
