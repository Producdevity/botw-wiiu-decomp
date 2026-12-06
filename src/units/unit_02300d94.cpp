#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1007e1d0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_023006f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022f88cc(storage, a);
    *(const void**)((char*)storage + 12) = &data_1007e1d0;
    void* member = (char*)storage + 144;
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

extern "C" void fn_0230078c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_023007e8() { return 1; }

typedef int s32;

extern "C" void fn_022f9758(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1007e1c4;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x90];
    unsigned char member_90[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_02300868(void* object) {
    TypeRecord record;

    fn_022f9758(object);
    record.base = &data_10263910;
    record.type = &data_1007e1c4;
    fn_030e9aa8(object, static_cast<SubobjectOwner*>(object)->member_90, &record.type);
}

extern "C" bool fn_023008bc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023008c8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023008d4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023008e0(void* p) { return false; }

extern "C" bool fn_023008e8(void* p) { return false; }

extern "C" bool fn_023008f0(void* p) { return true; }

extern "C" bool fn_023008f8(void* p) { return false; }

extern "C" bool fn_02300900(void* p) { return false; }

extern "C" bool fn_02300908(void* p) { return true; }

extern "C" void* fn_02300914(void*, void*) { return 0; }

extern "C" int fn_0230091c(const void*) { return 0; }

extern "C" bool fn_02300924(void* p) { return true; }

extern "C" void* fn_0230092c(const void*) { return 0; }

extern "C" bool fn_02300934(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02300948(void*) {}

extern "C" void* fn_0230094c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02300954(void*, const void*) { return true; }

extern "C" const float data_1007e1cc;

extern "C" float fn_0230095c(void* p) { return data_1007e1cc; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489b48, data_10489b4c, data_1007e1b0, Pointer,
                            data_10487160, data_1048715c, data_1007e1a0, Pointer, data_10487130,
                            data_10487158, data_1007e190, Token, data_10485ed4, data_10486d3c,
                            data_1007e180, Token, data_10485ed0, data_10486d38, data_1007e170);

extern "C" bool fn_02300968(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int data_1007e358;

extern "C" void* fn_02300aa8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(152);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022f88cc(storage, a);
    *(const void**)((char*)storage + 12) = &data_1007e358;
    void* member = (char*)storage + 144;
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

extern "C" void fn_02300b3c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02300b98(void* p) { return true; }

extern "C" unsigned data_104b6248;

extern "C" float data_104b624c;

extern "C" float data_104b6250;

extern "C" unsigned data_104b6254;

extern "C" const float data_1007e34c;

extern "C" const float data_1007e350;

extern "C" void fn_02300d94() {
    data_104b6248 = 0;
    data_104b624c = data_1007e34c;
    data_104b6250 = data_1007e350;
    data_104b6254 = 0x8004efu;
}

extern "C" bool fn_02300dd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02300de0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02300dec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02300df8(void* p) { return false; }

extern "C" bool fn_02300e00(void* p) { return false; }

extern "C" bool fn_02300e08(void* p) { return true; }

extern "C" bool fn_02300e10(void* p) { return false; }

extern "C" bool fn_02300e18(void* p) { return false; }

extern "C" bool fn_02300e20(void* p) { return true; }

extern "C" void* fn_02300e2c(void*, void*) { return 0; }

extern "C" int fn_02300e34(const void*) { return 0; }

extern "C" bool fn_02300e3c(void* p) { return true; }

extern "C" void* fn_02300e44(const void*) { return 0; }

extern "C" bool fn_02300e4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02300e60(void*) {}

extern "C" void* fn_02300e64(const void*, unsigned int) { return 0; }

extern "C" bool fn_0230101c(void*, const void*) { return true; }

extern "C" const float data_1007e354;

extern "C" float fn_02301024(void* p) { return data_1007e354; }
