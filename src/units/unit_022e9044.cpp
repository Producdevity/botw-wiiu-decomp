#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1007a628;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02437f54(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022e8e6c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02437f54(storage, a);
    *(const void**)((char*)storage + 12) = &data_1007a628;
    void* member = (char*)storage + 96;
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

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022e8f00(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_022e8f5c(void* p) { return true; }

typedef int s32;

extern "C" void fn_0243800c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1007a608;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x60];
    unsigned char member_60[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_022e8ff0(void* object) {
    TypeRecord record;

    fn_0243800c(object);
    record.base = &data_10263910;
    record.type = &data_1007a608;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_60, &record.type);
}

extern "C" unsigned data_104b565c;

extern "C" float data_104b5660;

extern "C" float data_104b5664;

extern "C" unsigned data_104b5668;

extern "C" const float data_1007a614;

extern "C" const float data_1007a618;

extern "C" void fn_022e9044() {
    data_104b565c = 0;
    data_104b5660 = data_1007a614;
    data_104b5664 = data_1007a618;
    data_104b5668 = 0x8004efu;
}

extern "C" bool fn_022e9084(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e9090(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e909c(void* p) { return false; }

extern "C" bool fn_022e90a4(void* p) { return false; }

extern "C" bool fn_022e90ac(void* p) { return true; }

extern "C" bool fn_022e90b4(void* p) { return false; }

extern "C" bool fn_022e90bc(void* p) { return false; }

extern "C" bool fn_022e90c4(void* p) { return true; }

extern "C" void* fn_022e90d0(void*, void*) { return 0; }

extern "C" int fn_022e90d8(const void*) { return 0; }

extern "C" bool fn_022e90e0(void* p) { return true; }

extern "C" void* fn_022e90e8(const void*) { return 0; }

extern "C" bool fn_022e90f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e9104(void*) {}

extern "C" void* fn_022e9108(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e9110(void*, const void*) { return true; }

extern "C" bool fn_022e917c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104899c0, data_104899bc, data_1007a5f4, Pointer,
                            data_10489210, data_1048920c, data_1007a5e4, Pointer, data_10487130,
                            data_10487158, data_1007a5d4, Token, data_10485ed4, data_10486d3c,
                            data_1007a5c4, Token, data_10485ed0, data_10486d38, data_1007a5b4);

extern "C" bool fn_022e9184(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
