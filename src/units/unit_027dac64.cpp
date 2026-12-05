#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027da6d4(const unsigned char*) { return false; }

extern "C" unsigned fn_027da6dc(void* p) { return *(unsigned*)((char*)p + 32); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_028a4abc(void*, const void*);

extern "C" unsigned char data_10134394[];

extern "C" void* fn_027da6e4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(136);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_028a4abc(storage, a);
    *(const void**)((char*)storage + 12) = data_10134394;
    *(unsigned*)((char*)storage + 128) = 0;
    *(unsigned*)((char*)storage + 132) = 0;
    return storage;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_027da754_4c {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_027da754_0 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
    unsigned char unknown_3c[16];
    Opaque_027da754_4c member_4c;

    void release() {
        if (&member_4c) {
            member_4c.release();
        }
        handle_20.release();
        fn_037b7d90(this, 0);
    }
};

struct Opaque_027da754 {
    Opaque_027da754_0 member_0;
};

extern "C" void fn_027da754(Opaque_027da754* self, unsigned flags) {
    if (self) {
        if (&self->member_0) {
            self->member_0.release();
        }
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_027da824(void*, void*) { return true; }

extern "C" unsigned char data_10134374[];

extern "C" unsigned char data_10134380[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_027dabf0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134374;
        fn_030e9d18(self, (char*)self + 128, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10134380;
    }
    fn_030e9d18(self, (char*)self + 132, &key);
}

extern "C" bool fn_027dada4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027dadb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027dadbc(void*) { return false; }

extern "C" bool fn_027dadc4(void*) { return false; }

extern "C" bool fn_027dadcc(void* p) { return true; }

extern "C" bool fn_027dadd4(void* p) { return false; }

extern "C" bool fn_027daddc(void*) { return true; }

extern "C" void fn_027dade4(void*) {}

namespace {
struct PointerArrayCount {
    unsigned char storage[24];
    int count;
};
} // namespace

extern "C" int fn_027dadf4(const void* object) {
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

extern "C" void* fn_027dadfc(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_027dae1c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027dae24(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048cf30, data_1048cf34, data_10134318, Pointer,
                            data_1048b260, data_1048b25c, data_101342f8, Pointer, data_10485ed8,
                            data_10486e88, data_101342e8, Pointer, data_10485ed0, data_10486d38,
                            data_101342c8);

extern "C" bool fn_027dae34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
