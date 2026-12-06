#include "botw/ranged_handle.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_0267e344 {
    unsigned char unknown_0[172];
    RangedHandle handle_ac;
};

static inline void destroy(Opaque_0267e344* self, unsigned flags) {
    if (self) {
        self->handle_ac.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" void fn_0267e344(void* object, unsigned flags) {
    destroy(static_cast<Opaque_0267e344*>(object), flags);
}

extern "C" int fn_0267e3c4(void* object) {
    *(int*)((char*)object + 168) = 0x64;
    return 1;
}

typedef int s32;

extern "C" void fn_0370de48(void*, int);

extern "C" void fn_0370e02c(void*);

namespace {
struct Owner {
    char unknown_0[0x330];
    s32 active;
    char unknown_334[0x60];
    void* handle;
};
} // namespace

extern "C" void fn_0267e3d4(void** object) {
    Owner* owner;
    void* handle;

    owner = (Owner*)*object;
    if ((owner != 0) && ((s32)owner->active != 0)) {
        handle = owner->handle;
        if (handle != 0) {
            fn_0370e02c(handle);
            fn_0370de48(owner->handle, 1);
        }
    }
}

extern "C" float fn_02b6bce4(void*, void*);

extern "C" float fn_0267f9c0(void* object, void* arg1) {
    return fn_02b6bce4(*(void**)object, arg1);
}

extern "C" void* fn_02b32b50(void*, void*, void*, void*);

extern "C" void* fn_02680294(void*, void*, void*, void*, void*);

extern "C" void* fn_025975ac(void*);

extern "C" void fn_02681554(void** self) {
    void* spC;
    void* sp10;
    void* sp8;
    sp8 = (void*)(-1);
    fn_02b32b50(*self, &spC, &sp10, &sp8);
    fn_02680294(self, spC, sp10, sp8, (void*)(-1));
    fn_025975ac(self);
}

extern "C" bool fn_02681d74(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02681ee8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02681ef4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02681f00(void* p) { return false; }

extern "C" bool fn_02681f08(void* p) { return false; }

extern "C" bool fn_02681f10(void* p) { return true; }

extern "C" bool fn_02681f18(void* p) { return false; }

extern "C" bool fn_02681f20(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02682084(const void* object) {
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

extern "C" void* fn_0268208c(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_026820ac(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026820b4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" bool fn_026820c4(void* p) { return true; }

typedef bool (*Query)(void*);

extern "C" bool fn_026820cc(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 12);
    return !((Query)vtable[83])(p);
}

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048c444, data_1048c448, data_10108298, Pointer,
                            data_1048b288, data_1048b284, data_10108258, Pointer, data_10485ed8,
                            data_10486e88, data_10108248, Pointer, data_10485ed0, data_10486d38,
                            data_10108238);

extern "C" bool fn_02682100(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
