#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

struct Opaque_027e8e38;

extern "C" void fn_027e8e38(Opaque_027e8e38* self, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_024cc7e4_e8 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_024cc7e4 {
    unsigned char unknown_0[188];
    unsigned char handle_bc[4];
    unsigned char unknown_c0[24];
    unsigned char handle_d8[4];
    unsigned char unknown_dc[12];
    Opaque_024cc7e4_e8 member_e8;
};

extern "C" void fn_024cc7e4(Opaque_024cc7e4* self, unsigned flags) {
    if (self) {
        if (&self->member_e8) {
            self->member_e8.release();
        }
        fn_0378da14(self->handle_d8);
        fn_0378da14(self->handle_bc);
        fn_027e8e38((Opaque_027e8e38*)self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_024cdc10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024cdc1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024cdc28(void* p) { return false; }

extern "C" bool fn_024cdc30(void* p) { return false; }

extern "C" bool fn_024cdc38(void* p) { return true; }

extern "C" bool fn_024cdc40(void* p) { return false; }

extern "C" bool fn_024cdc48(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_024cdc60(const void* object) {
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

extern "C" void* fn_024cdc68(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_024cdc88(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024cdc90(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b270, data_1048b26c, data_100c9154, Pointer,
                            data_1048b268, data_1048b264, data_100c9144, Pointer, data_1048b260,
                            data_1048b25c, data_100c90ec, Token, data_10485ed8, data_10486e88,
                            data_100c90dc, Token, data_10485ed0, data_10486d38, data_100c90cc);

extern "C" bool fn_024cdca0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
