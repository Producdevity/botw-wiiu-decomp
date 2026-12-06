#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02666440(void* object, int value);

extern "C" void fn_0308e6d0(void*);

struct Opaque_02664544_158 {
    RangedHandle handle_0;

    void release() { handle_0.release(); }
};

struct Opaque_02664544 {
    unsigned char unknown_0[344];
    Opaque_02664544_158 member_158;
};

extern "C" void fn_02664544(Opaque_02664544* self, unsigned flags) {
    if (self) {
        if (&self->member_158) {
            self->member_158.release();
        }
        fn_02666440(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" unsigned data_104da46c;

extern "C" float data_104da470;

extern "C" float data_104da474;

extern "C" unsigned data_104da478;

extern "C" const float data_10103a9c;

extern "C" const float data_10103aa0;

extern "C" void fn_026646ac() {
    data_104da46c = 0;
    data_104da470 = data_10103a9c;
    data_104da474 = data_10103aa0;
    data_104da478 = 0x8004efu;
}

extern "C" bool fn_026646ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026646f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02664704(void* p) { return false; }

extern "C" bool fn_0266470c(void* p) { return false; }

extern "C" bool fn_02664714(void* p) { return true; }

extern "C" bool fn_0266471c(void* p) { return false; }

extern "C" bool fn_02664724(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_0266473c(const void* object) {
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

extern "C" void* fn_02664744(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02664764(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0266476c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048c2cc, data_1048c2d0, data_10103a6c, Pointer,
                            data_1048c2c4, data_1048c2c8, data_10103a5c, Pointer, data_1048c2bc,
                            data_1048c2c0, data_10103a2c, Token, data_10485ed8, data_10486e88,
                            data_10103a1c, Token, data_10485ed0, data_10486d38, data_10103a0c);

extern "C" bool fn_02664780(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
