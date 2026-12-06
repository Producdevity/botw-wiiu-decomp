#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_0299499c_c8 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_0299499c {
    unsigned char unknown_0[72];
    RangedHandle handle_48;
    unsigned char unknown_64[16];
    RangedHandle handle_74;
    unsigned char unknown_90[16];
    RangedHandle handle_a0;
    unsigned char unknown_bc[12];
    Opaque_0299499c_c8 member_c8;
};

extern "C" void fn_0299499c(Opaque_0299499c* self, unsigned flags) {
    if (self) {
        if (&self->member_c8) {
            self->member_c8.release();
        }
        self->handle_a0.release();
        self->handle_74.release();
        self->handle_48.release();
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

typedef float f32;

extern "C" void fn_02b83104(void*, void*, void*, float);

extern "C" f32 data_10176024;

namespace {
struct Target {
    unsigned char unknown_0[0xE8];
    void* const* vtable;
};

struct Holder {
    Target* target;
    unsigned char unknown_4[0x100];
    unsigned char member[1];
};
} // namespace

extern "C" void fn_02995644(void** object) {
    Holder* self = (Holder*)object;
    Target* target = self->target;
    fn_02b83104(0, ((void* (*)(void*))target->vtable[91])(target), self->member, data_10176024);
}

extern "C" bool fn_0299a5d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0299a5dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0299a5e8(void* p) { return false; }

extern "C" bool fn_0299a5f0(void* p) { return false; }

extern "C" bool fn_0299a5f8(void* p) { return true; }

extern "C" bool fn_0299a600(void* p) { return false; }

extern "C" bool fn_0299a608(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0299a76c(const void* object) {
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

extern "C" void* fn_0299a774(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_0299a794(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0299a79c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e374, data_1048e370, data_10175f60, Token,
                            data_10485ed8, data_10486e88, data_10175f50, Token, data_10485ed0,
                            data_10486d38, data_10175f40);

extern "C" bool fn_0299a7ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
