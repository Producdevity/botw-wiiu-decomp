#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/lookup_copy.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_028211c4(void* p) { return false; }

extern "C" void fn_027fe828(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_0282164c {
    unsigned char unknown_0[84];
    RangedHandle handle_54;
    unsigned char unknown_70[76];
    unsigned char handle_bc[4];
};

extern "C" void fn_0282164c(Opaque_0282164c* self, unsigned flags) {
    if (self) {
        fn_0378da14(self->handle_bc);
        self->handle_54.release();
        fn_027fe828(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" unsigned char data_1013ef50[];

extern "C" unsigned char data_1013ef5c[];

extern "C" unsigned char data_1013ef70[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027fea3c(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" void fn_02822374(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_027fea3c(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1013ef50;
            fn_030e9b44(self, (char*)self + 36, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1013ef5c;
        }
        fn_030e9d18(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1013ef50;
        key.string = (const char*)data_1013ef70;
    }
    fn_030e9d18(self, (char*)self + 44, &key);
}

extern "C" bool fn_02b37068(void* object);

extern "C" bool fn_02822410(void* self) {
    if (*(char*)((char*)self + 112) == 0) {
        if (fn_02b37068((char*)self + 84))
            return true;
    }
    return false;
}

extern "C" bool fn_02822520(void* owner, const lookup_copy::FloatTriple& input, const void* key) {
    return lookup_copy::store_float_triple(owner, input, key);
}

extern "C" bool fn_02822694(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028226a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028226ac(void* p) { return false; }

extern "C" bool fn_028226b4(void* p) { return false; }

extern "C" bool fn_028226bc(void* p) { return true; }

extern "C" bool fn_028226c4(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02822828(const void* object) {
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

extern "C" void* fn_02822830(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02822850(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02822858(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

extern "C" void* fn_02822868(void* p) { return (char*)p + 16; }

extern "C" void* fn_02822870(void* p) { return (char*)p + 16; }

extern "C" void* fn_02822878(void* p) { return (char*)p + 16; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d384, data_1048d380, data_1013eee4, Pointer,
                            data_1048d0d8, data_1048d0dc, data_1013ee54, Pointer, data_10485ed8,
                            data_10486e88, data_1013ee44, Pointer, data_10485ed0, data_10486d38,
                            data_1013ee34);

extern "C" bool fn_02822880(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
