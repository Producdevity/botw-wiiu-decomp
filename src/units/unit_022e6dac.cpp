#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"

extern "C" float fn_022e56a0(void* object) {
    char** source = (char**)((char*)object + 16);
    float value = *(float*)*source;
    return *(float*)((char*)object + 96) + value;
}

extern "C" bool fn_022e56b4(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02437f54(void*, const void*);

extern "C" unsigned char data_10079a7c[];

extern "C" void* fn_022e56bc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_02437f54(storage, arg);
    *(const void**)((char*)storage + 12) = data_10079a7c;
    return storage;
}

extern "C" bool fn_022e5720(void*, void*) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_02438238(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10079a60;

extern "C" s32 data_10079a64;

extern "C" void fn_022e5728(void* object) {
    fn_02438238(object);
    fn_037946f0(object, (s32)&data_10079a64, 0, 0, 0, data_10079a60);
}

extern "C" bool fn_022e5784(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e5790(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e579c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e57a8(void*) { return false; }

extern "C" bool fn_022e57b0(void*) { return false; }

extern "C" bool fn_022e57b8(void* p) { return true; }

extern "C" bool fn_022e57c0(void* p) { return false; }

extern "C" bool fn_022e57c8(void* p) { return false; }

extern "C" bool fn_022e57d0(void*) { return true; }

extern "C" void fn_022e57d8(void*) {}

extern "C" void* fn_022e57dc(void*, void*) { return 0; }

extern "C" int fn_022e57e4(const void*) { return 0; }

extern "C" bool fn_022e57ec(void*, void*, void*) { return true; }

extern "C" void* fn_022e57f4(const void*) { return 0; }

extern "C" bool fn_022e57fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e5810(void*) {}

extern "C" void* fn_022e5814(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e581c(void*, const void*) { return true; }

extern "C" bool fn_022e5888(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489978, data_10489974, data_10079a50, Pointer,
                            data_10489210, data_1048920c, data_10079a40, Pointer, data_10487130,
                            data_10487158, data_10079a30, Token, data_10485ed4, data_10486d3c,
                            data_10079a20, Token, data_10485ed0, data_10486d38, data_10079a10);

extern "C" bool fn_022e5890(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022e59d0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_022f88cc(void*, const void*);

extern "C" unsigned char data_10079c08[];

extern "C" void* fn_022e5a2c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_022f88cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10079c08;
    return storage;
}

extern "C" bool fn_022e5a90(void*, void*) { return true; }

extern "C" void fn_022f89fc(void*, void*);

extern "C" f32 data_10079bf4;

extern "C" s32 data_10079bf8;

extern "C" void fn_022e5a98(void* object, void* context) {
    fn_022f89fc(object, context);
    fn_037946f0(object, (s32)&data_10079bf8, 0, 0, 0, data_10079bf4);
}

extern "C" bool fn_022e5af4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e5b00(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e5b0c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e5b18(void*) { return false; }

extern "C" bool fn_022e5b20(void*) { return false; }

extern "C" bool fn_022e5b28(void* p) { return true; }

extern "C" bool fn_022e5b30(void* p) { return false; }

extern "C" bool fn_022e5b38(void* p) { return false; }

extern "C" bool fn_022e5b40(void*) { return true; }

extern "C" void fn_022e5b48(void*) {}

extern "C" void* fn_022e5b4c(void*, void*) { return 0; }

extern "C" int fn_022e5b54(const void*) { return 0; }

extern "C" bool fn_022e5b5c(void*, void*, void*) { return true; }

extern "C" void* fn_022e5b64(const void*) { return 0; }

extern "C" bool fn_022e5b6c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e5b80(void*) {}

extern "C" void* fn_022e5b84(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e5b8c(void*, const void*) { return true; }

extern "C" const float data_10079c04;

extern "C" float fn_022e5b94(void* p) { return data_10079c04; }

extern "C" void fn_022e5ce0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void* fn_022e6004(void*, const void*);

extern "C" unsigned char data_10079d78[];

extern "C" void* fn_022e5d3c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(156);
        if (!storage)
            return storage;
    }
    fn_022e6004(storage, arg);
    *(const void**)((char*)storage + 12) = data_10079d78;
    return storage;
}

extern "C" void fn_022e6408(void*);

extern "C" f32 data_10079d68;

extern "C" s32 data_10079d6c;

extern "C" void fn_022e5da4(void* object) {
    fn_022e6408(object);
    fn_037946f0(object, (s32)&data_10079d6c, 1, 0, 0, data_10079d68);
}

extern "C" bool fn_022e5e00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e5e0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e5e18(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e5e24(void*) { return false; }

extern "C" bool fn_022e5e2c(void*) { return false; }

extern "C" bool fn_022e5e34(void* p) { return true; }

extern "C" bool fn_022e5e3c(void* p) { return false; }

extern "C" bool fn_022e5e44(void* p) { return false; }

extern "C" bool fn_022e5e4c(void*) { return true; }

extern "C" void fn_022e5e54(void*) {}

extern "C" void* fn_022e5e58(void*, void*) { return 0; }

extern "C" int fn_022e5e60(const void*) { return 0; }

extern "C" bool fn_022e5e68(void*, void*, void*) { return true; }

extern "C" void* fn_022e5e70(const void*) { return 0; }

extern "C" bool fn_022e5e78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e5e8c(void*) {}

extern "C" void* fn_022e5e90(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e5e98(void*, const void*) { return true; }

extern "C" int fn_022e5ea0(void* p) { return 8192; }

extern "C" const float data_10079d74;

extern "C" float fn_022e5ea8(void* p) { return data_10079d74; }

extern "C" void fn_022e6184(void* object, unsigned flags);

extern "C" void fn_022e5fb0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022e6184, 0, 0>(object, release_flags);
}

extern "C" bool fn_022e620c(void* p) { return true; }

namespace {
struct VtableE8Holder {
    char unknown_0[0xE8];
    void* const* vtable;
};
struct Target {
    char unknown_0[8];
    unsigned flags;
};
} // namespace

extern "C" int fn_022e6334(void** holder) {
    void* object = *holder;
    Target* target = static_cast<Target*>((reinterpret_cast<void* (*)(void*)>(
        static_cast<VtableE8Holder*>(object)->vtable[195]))(object));

    if (target != 0 && ((target->flags >> 6) & 1)) {
        return 1;
    }
    return 0;
}

extern "C" bool fn_022e6e00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022e6e44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e6e50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e6e5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e6e68(void* p) { return false; }

extern "C" bool fn_022e6e70(void* p) { return false; }

extern "C" bool fn_022e6e78(void* p) { return true; }

extern "C" bool fn_022e6e80(void* p) { return false; }

extern "C" bool fn_022e6e88(void* p) { return false; }

extern "C" bool fn_022e6e90(void* p) { return true; }

extern "C" void* fn_022e6e9c(void*, void*) { return 0; }

extern "C" int fn_022e6ea4(const void*) { return 0; }

extern "C" bool fn_022e6eac(void* p) { return true; }

extern "C" void* fn_022e6eb4(const void*) { return 0; }

extern "C" bool fn_022e6ebc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e6ed0(void*) {}

extern "C" void* fn_022e6ed4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e706c(void*, const void*) { return true; }

extern "C" int fn_022e7130(void* p) { return 8192; }

extern "C" const float data_10079efc;

extern "C" float fn_022e7138(void* p) { return data_10079efc; }
