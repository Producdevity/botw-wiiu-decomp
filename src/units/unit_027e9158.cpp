#include "botw/pointer_array_accessors.h"
#include "botw/ranged_handle.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_037b7d90(void* object, unsigned flags);

struct Opaque_027e8e38_4c {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_027e8e38_0 {
    unsigned char unknown_0[32];
    RangedHandle handle_20;
    unsigned char unknown_3c[16];
    Opaque_027e8e38_4c member_4c;

    void release() {
        if (&member_4c) {
            member_4c.release();
        }
        handle_20.release();
        fn_037b7d90(this, 0);
    }
};

struct Opaque_027e8e38 {
    Opaque_027e8e38_0 member_0;
};

extern "C" void fn_027e8e38(Opaque_027e8e38* self, unsigned flags) {
    if (self) {
        if (&self->member_0) {
            self->member_0.release();
        }
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" int fn_027e8f08() { return 1; }

extern "C" void fn_028a4f60(void*);

extern "C" void fn_037b8798(void*, void*, int, int, void*);

namespace {
struct DualHandleVtableOwner {
    char unknown_0[0x80];
    unsigned char* kind_first;
    unsigned char* kind_second;
    void* handle_first;
    void* const* vtable_first;
    void* handle_second;
    void* const* vtable_second;
    unsigned char use_first;
};
} // namespace

extern "C" void fn_027e8f7c(void* object) {
    fn_028a4f60(object);
    if (static_cast<DualHandleVtableOwner*>(object)->use_first != 0) {
        reinterpret_cast<int (*)(void*)>(
            static_cast<DualHandleVtableOwner*>(object)->vtable_first[7])(
            &static_cast<DualHandleVtableOwner*>(object)->handle_first);
        fn_037b8798(object, static_cast<DualHandleVtableOwner*>(object)->handle_first,
                    *static_cast<DualHandleVtableOwner*>(object)->kind_first, 0, 0);
        static_cast<DualHandleVtableOwner*>(object)->use_first = 0;
        return;
    }
    reinterpret_cast<int (*)(void*)>(static_cast<DualHandleVtableOwner*>(object)->vtable_second[7])(
        &static_cast<DualHandleVtableOwner*>(object)->handle_second);
    fn_037b8798(object, static_cast<DualHandleVtableOwner*>(object)->handle_second,
                *static_cast<DualHandleVtableOwner*>(object)->kind_second, 0, 0);
}

extern "C" void fn_027e9030(int a0) {}

extern "C" unsigned data_104e6180;

extern "C" float data_104e6184;

extern "C" float data_104e6188;

extern "C" unsigned data_104e618c;

extern "C" const float data_10136f90;

extern "C" const float data_10136f94;

extern "C" void fn_027e9158() {
    data_104e6180 = 0;
    data_104e6184 = data_10136f90;
    data_104e6188 = data_10136f94;
    data_104e618c = 0x8004efu;
}

extern "C" bool fn_027e9198(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027e91a4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027e91b0(void* p) { return false; }

extern "C" bool fn_027e91b8(void* p) { return false; }

extern "C" bool fn_027e91c0(void* p) { return true; }

extern "C" bool fn_027e91c8(void* p) { return false; }

extern "C" bool fn_027e91d0(void* p) { return true; }

extern "C" int fn_027e91e8(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027e91f0(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027e9210(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027e9218(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b268, data_1048b264, data_10136f48, Pointer,
                            data_1048b260, data_1048b25c, data_10136f38, Pointer, data_10485ed8,
                            data_10486e88, data_10136f28, Pointer, data_10485ed0, data_10486d38,
                            data_10136f18);

extern "C" bool fn_027e9228(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
