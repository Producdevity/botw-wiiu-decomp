#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_027471fc(void* p) { return true; }

extern "C" void fn_026fad78(void* object, int value);

extern "C" void fn_0308e6d0(void*);

struct Opaque_02747360_2cc {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_02747360 {
    unsigned char unknown_0[716];
    Opaque_02747360_2cc member_2cc;
};

extern "C" void fn_02747360(Opaque_02747360* self, unsigned flags) {
    if (self) {
        if (&self->member_2cc) {
            self->member_2cc.release();
        }
        fn_026fad78(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_027478c8(void* a, void* b);

extern "C" bool fn_02747984(void* a, int* b) {
    if (*b == 3) {
        fn_027478c8(a, b);
        return true;
    }
    return false;
}

extern "C" bool fn_02747c44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02747c50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02747c5c(void* p) { return false; }

extern "C" bool fn_02747c64(void* p) { return false; }

extern "C" bool fn_02747c6c(void* p) { return true; }

extern "C" bool fn_02747c74(void* p) { return false; }

extern "C" bool fn_02747c7c(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02747c94(const void* object) {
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

extern "C" void* fn_02747c9c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02747cbc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02747cc4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_02747cd4(void* p) { return true; }

extern "C" int fn_02747cdc(void* p) { return 11; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048cb14, data_1048cb18, data_10122c10, Pointer,
                            data_1048b498, data_1048b49c, data_10122c00, Pointer, data_1048b490,
                            data_1048b494, data_10122bd0, Token, data_10485ed8, data_10486e88,
                            data_10122bc0, Token, data_10485ed0, data_10486d38, data_10122bb0);

extern "C" bool fn_02747ce4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
