#include "botw/ranged_handle.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_029a9e48_48 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_029a9e48 {
    unsigned char unknown_0[36];
    unsigned char handle_24[4];
    unsigned char unknown_28[8];
    unsigned char handle_30[4];
    unsigned char unknown_34[8];
    unsigned char handle_3c[4];
    unsigned char unknown_40[8];
    Opaque_029a9e48_48 member_48;
};

extern "C" void fn_029a9e48(Opaque_029a9e48* self, unsigned flags) {
    if (self) {
        if (&self->member_48) {
            self->member_48.release();
        }
        fn_0378da14(self->handle_3c);
        fn_0378da14(self->handle_30);
        fn_0378da14(self->handle_24);
        fn_037b7d90(self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" bool fn_029a9ef8(void* p) { return true; }

struct Opaque_029a9fd8 {
    unsigned char unknown_00[36];
    unsigned char handle_24[12];
    unsigned char handle_30[12];
    unsigned char handle_3c[12];
    unsigned char unknown_48[52];
    unsigned char flag;
};

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_029a9f00(void* object);

extern "C" void fn_029a9fd8(Opaque_029a9fd8* self) {
    self->flag = false;
    fn_0378da14(self->handle_30);
    fn_0378da14(self->handle_3c);
    fn_0378da14(self->handle_24);
    fn_029a9f00(self);
}

struct Opaque_029aa128 {
    unsigned char unknown_00[36];
    unsigned char handle_24[12];
    unsigned char handle_30[12];
    unsigned char handle_3c[4];
};

extern "C" int fn_02e1aeec(void* context);

extern "C" void fn_0378da14(void* handle);

extern "C" bool fn_0378da88(void* context);

extern "C" void fn_029aa128(Opaque_029aa128* self) {
    if (fn_0378da88(self->handle_30) || fn_0378da88(self->handle_3c) ||
        fn_0378da88(self->handle_24)) {
        if (fn_02e1aeec(0) == 0) {
            fn_0378da14(self->handle_30);
            fn_0378da14(self->handle_3c);
            fn_0378da14(self->handle_24);
        }
    }
}

extern "C" void fn_0378da14(void*);

extern "C" bool fn_0378da88(void*);

extern "C" void fn_0378dc60(int, int);

namespace {
struct Handle {
    char data[12];
};

struct Object {
    char unknown_0[0x24];
    Handle current;
    Handle first;
    Handle second;
};
} // namespace

extern "C" void fn_029aa1a8(void* object) {
    Handle* slot;
    if (fn_0378da88(&((Object*)object)->current) != 0) {
        slot = &((Object*)object)->first;
        if (fn_0378da88(slot) == 0) {
            fn_0378dc60((int)slot, (int)&((Object*)object)->current);
        } else {
            slot = &((Object*)object)->second;
            if (fn_0378da88(slot) == 0) {
                fn_0378dc60((int)slot, (int)&((Object*)object)->current);
            }
        }
        fn_0378da14(&((Object*)object)->current);
    }
}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_10177fd0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029aaa5c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10177fd0;
    }
    fn_030ea284(self, (char*)self + 32, &key);
}

extern "C" bool fn_029ab020(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_029ab02c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_029ab038(void* p) { return false; }

extern "C" bool fn_029ab040(void* p) { return false; }

extern "C" bool fn_029ab048(void* p) { return true; }

extern "C" bool fn_029ab050(void* p) { return false; }

extern "C" bool fn_029ab058(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_029ab070(const void* object) {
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

extern "C" void* fn_029ab078(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_029ab098(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_029ab0a0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e3c8, data_1048e3cc, data_10177ee0, Token,
                            data_10485ed8, data_10486e88, data_10177ed0, Token, data_10485ed0,
                            data_10486d38, data_10177ec0);

extern "C" bool fn_029ab0b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
