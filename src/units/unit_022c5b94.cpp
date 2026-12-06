#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022c5658(const unsigned char*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c5660(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int data_10075664;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023b9a60(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022c56bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023b9a60(storage, a);
    *(const void**)((char*)storage + 12) = &data_10075664;
    void* member = (char*)storage + 28;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_023b9aec(void* object, unsigned flags);

extern "C" void fn_022c5750(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023b9aec, 0, 0>(object, release_flags);
}

extern "C" void fn_023b9ebc(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_022c582c(void* object) {
    fn_023b9ebc(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

typedef int s32;

extern "C" void fn_023ba02c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1007565c;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x1C];
    unsigned char member_1c[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_022c587c(void* object) {
    TypeRecord record;

    fn_023ba02c(object);
    record.base = &data_10263910;
    record.type = &data_1007565c;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_1c, &record.type);
}

extern "C" bool fn_022c58d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c58dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c58e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c58f4(void* p) { return false; }

extern "C" bool fn_022c58fc(void* p) { return false; }

extern "C" bool fn_022c5904(void* p) { return true; }

extern "C" bool fn_022c590c(void* p) { return false; }

extern "C" bool fn_022c5914(void* p) { return false; }

extern "C" bool fn_022c591c(void* p) { return true; }

extern "C" void* fn_022c5928(void*, void*) { return 0; }

extern "C" int fn_022c5930(const void*) { return 0; }

extern "C" bool fn_022c5938(void* p) { return true; }

extern "C" void* fn_022c5940(const void*) { return 0; }

extern "C" bool fn_022c5948(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c595c(void*) {}

extern "C" void* fn_022c5960(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c5968(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048982c, data_10489830, data_10075648, Pointer,
                            data_10489824, data_10489828, data_10075638, Pointer, data_10485ed4,
                            data_10486d3c, data_10075628, Pointer, data_10485ed0, data_10486d38,
                            data_10075618);

extern "C" bool fn_022c5970(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0214bae4(void*, const void*);

extern "C" unsigned char data_100757ac[];

extern "C" void* fn_022c5a6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0214bae4(storage, arg);
    *(const void**)((char*)storage + 12) = data_100757ac;
    return storage;
}

extern "C" void fn_0214bb48(void* object, unsigned flags);

extern "C" void fn_022c5ad0(void* object, unsigned flags) {
    teardown::destroy<fn_0214bb48, 0, 0>(object, flags);
}

typedef unsigned char u8;

extern "C" int fn_03677224(void*);

extern "C" void* data_1047be88;

namespace {
struct Flags {
    char unknown_0[6];
    u8 bits;
};
struct Owner {
    char unknown_0[0x444];
    Flags* flags;
};
} // namespace

extern "C" s32 fn_022c5b38(void** handle) {
    s32 result = 1;

    if (!(((Owner*)*handle)->flags->bits & 6) && fn_03677224(data_1047be88) == 0) {
        result = 0;
    }
    return result == 0;
}

extern "C" unsigned data_104b3c5c;

extern "C" float data_104b3c60;

extern "C" float data_104b3c64;

extern "C" unsigned data_104b3c68;

extern "C" const float data_100757a4;

extern "C" const float data_100757a8;

extern "C" void fn_022c5b94() {
    data_104b3c5c = 0;
    data_104b3c60 = data_100757a4;
    data_104b3c64 = data_100757a8;
    data_104b3c68 = 0x8004efu;
}

extern "C" bool fn_022c5bd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c5be0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c5bec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c5bf8(void*) { return false; }

extern "C" bool fn_022c5c00(void*) { return false; }

extern "C" bool fn_022c5c08(void* p) { return true; }

extern "C" bool fn_022c5c10(void* p) { return false; }

extern "C" bool fn_022c5c18(void* p) { return false; }

extern "C" bool fn_022c5c20(void*) { return true; }

extern "C" void fn_022c5c28(void*) {}

extern "C" void* fn_022c5c2c(void*, void*) { return 0; }

extern "C" int fn_022c5c34(const void*) { return 0; }

extern "C" bool fn_022c5c3c(void*, void*, void*) { return true; }

extern "C" void* fn_022c5c44(const void*) { return 0; }

extern "C" bool fn_022c5c4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c5c60(void*) {}

extern "C" void* fn_022c5c64(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c5c6c(void*, const void*) { return true; }
