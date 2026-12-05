#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0226927c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02266c2c(void*, const void*);

extern "C" unsigned char data_10066b34[];

extern "C" void* fn_02269284(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_02266c2c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10066b34;
    return storage;
}

extern "C" bool fn_02269308(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02269314(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02269320(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226932c(void*) { return false; }

extern "C" bool fn_02269334(void*) { return false; }

extern "C" bool fn_0226933c(void* p) { return true; }

extern "C" bool fn_02269344(void* p) { return false; }

extern "C" bool fn_0226934c(void* p) { return false; }

extern "C" bool fn_02269354(void*) { return true; }

extern "C" void fn_0226935c(void*) {}

extern "C" void* fn_02269360(void*, void*) { return 0; }

extern "C" int fn_02269368(const void*) { return 0; }

extern "C" bool fn_02269370(void*, void*, void*) { return true; }

extern "C" void* fn_02269378(const void*) { return 0; }

extern "C" bool fn_02269380(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02269394(void*) {}

extern "C" void* fn_02269398(const void*, unsigned int) { return 0; }

extern "C" bool fn_022693a0(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02269528(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_02437f54(void*, const void*);

extern "C" unsigned char data_10066cbc[];

extern "C" void* fn_0226957c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_02437f54(storage, arg);
    *(const void**)((char*)storage + 12) = data_10066cbc;
    return storage;
}

typedef int s32;

typedef float f32;

extern "C" void fn_02438238(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10066c9c;

extern "C" s32 data_10066ca0;

extern "C" void fn_022695e0(void* object) {
    fn_02438238(object);
    fn_037946f0(object, (s32)&data_10066ca0, 0, 0, 0, data_10066c9c);
}

extern "C" bool fn_02269630(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226963c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02269648(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02269654(void*) { return false; }

extern "C" bool fn_0226965c(void*) { return false; }

extern "C" bool fn_02269664(void* p) { return true; }

extern "C" bool fn_0226966c(void*, void*) { return true; }

extern "C" bool fn_02269674(void* p) { return false; }

extern "C" bool fn_0226967c(void* p) { return false; }

extern "C" bool fn_02269684(void*) { return true; }

extern "C" void fn_0226968c(void*) {}

extern "C" void* fn_02269690(void*, void*) { return 0; }

extern "C" int fn_02269698(const void*) { return 0; }

extern "C" bool fn_022696a0(void*, void*, void*) { return true; }

extern "C" void* fn_022696a8(const void*) { return 0; }

extern "C" bool fn_022696b0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022696c4(void*) {}

extern "C" void* fn_022696c8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022696d0(void*, const void*) { return true; }

extern "C" bool fn_0226973c(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489218, data_10489214, data_10066c8c, Pointer,
                            data_10489210, data_1048920c, data_10066c7c, Pointer, data_10487130,
                            data_10487158, data_10066c6c, Token, data_10485ed4, data_10486d3c,
                            data_10066c5c, Token, data_10485ed0, data_10486d38, data_10066c4c);

extern "C" bool fn_02269744(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02269884(void* object, unsigned flags) {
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

extern "C" unsigned char data_10066e4c[];

extern "C" void* fn_022698e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_022f88cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_10066e4c;
    return storage;
}

extern "C" void fn_022f89fc(void*, void*);

extern "C" f32 data_10066e34;

extern "C" s32 data_10066e38;

extern "C" void fn_02269944(void* object, void* context) {
    fn_022f89fc(object, context);
    fn_037946f0(object, (s32)&data_10066e38, 0, 0, 0, data_10066e34);
}

extern "C" bool fn_02269994(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022699a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022699ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022699b8(void*) { return false; }

extern "C" bool fn_022699c0(void*) { return false; }

extern "C" bool fn_022699c8(void* p) { return true; }

extern "C" bool fn_022699d0(void*, void*) { return true; }

extern "C" bool fn_022699d8(void* p) { return false; }

extern "C" bool fn_022699e0(void* p) { return false; }

extern "C" bool fn_022699e8(void*) { return true; }

extern "C" void fn_022699f0(void*) {}

extern "C" void* fn_022699f4(void*, void*) { return 0; }

extern "C" int fn_022699fc(const void*) { return 0; }

extern "C" bool fn_02269a04(void*, void*, void*) { return true; }

extern "C" void* fn_02269a0c(const void*) { return 0; }

extern "C" bool fn_02269a14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02269a28(void*) {}

extern "C" void* fn_02269a2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02269a34(void*, const void*) { return true; }

extern "C" const float data_10066e48;

extern "C" float fn_02269a3c(void* p) { return data_10066e48; }

extern "C" void fn_02269b88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_10066fdc[];

extern "C" void* fn_02269be4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(40);
        if (!storage)
            return storage;
    }
    fn_02266c2c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10066fdc;
    return storage;
}

extern "C" bool fn_02269c68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02269c74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02269c80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02269c8c(void*) { return false; }

extern "C" bool fn_02269c94(void*) { return false; }

extern "C" bool fn_02269c9c(void* p) { return true; }

extern "C" bool fn_02269ca4(void* p) { return false; }

extern "C" bool fn_02269cac(void* p) { return false; }

extern "C" bool fn_02269cb4(void*) { return true; }

extern "C" void fn_02269cbc(void*) {}

extern "C" void* fn_02269cc0(void*, void*) { return 0; }

extern "C" int fn_02269cc8(const void*) { return 0; }

extern "C" bool fn_02269cd0(void*, void*, void*) { return true; }

extern "C" void* fn_02269cd8(const void*) { return 0; }

extern "C" bool fn_02269ce0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02269cf4(void*) {}

extern "C" void* fn_02269cf8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02269d00(void*, const void*) { return true; }

extern "C" void fn_02269e88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10067164[];

extern "C" void* fn_02269edc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    fn_02437f54(storage, arg);
    *(const void**)((char*)storage + 12) = data_10067164;
    return storage;
}

extern "C" f32 data_10067144;

extern "C" s32 data_10067148;

extern "C" void fn_02269f40(void* object) {
    fn_02438238(object);
    fn_037946f0(object, (s32)&data_10067148, 0, 0, 0, data_10067144);
}

extern "C" bool fn_02269f90(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02269f9c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02269fa8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02269fb4(void*) { return false; }

extern "C" bool fn_02269fbc(void*) { return false; }

extern "C" bool fn_02269fc4(void* p) { return true; }

extern "C" bool fn_02269fcc(void*, void*) { return true; }

extern "C" bool fn_02269fd4(void* p) { return false; }

extern "C" bool fn_02269fdc(void* p) { return false; }

extern "C" bool fn_02269fe4(void*) { return true; }

extern "C" void fn_02269fec(void*) {}

extern "C" void* fn_02269ff0(void*, void*) { return 0; }

extern "C" int fn_02269ff8(const void*) { return 0; }

extern "C" bool fn_0226a000(void*, void*, void*) { return true; }

extern "C" void* fn_0226a008(const void*) { return 0; }

extern "C" bool fn_0226a010(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226a024(void*) {}

extern "C" void* fn_0226a028(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226a030(void*, const void*) { return true; }

extern "C" bool fn_0226a09c(void* p) { return true; }

extern "C" void fn_0226a1e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_100672f4[];

extern "C" void* fn_0226a240(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(144);
        if (!storage)
            return storage;
    }
    fn_022f88cc(storage, arg);
    *(const void**)((char*)storage + 12) = data_100672f4;
    return storage;
}

extern "C" f32 data_100672dc;

extern "C" s32 data_100672e0;

extern "C" void fn_0226a2a4(void* object, void* context) {
    fn_022f89fc(object, context);
    fn_037946f0(object, (s32)&data_100672e0, 0, 0, 0, data_100672dc);
}

extern "C" bool fn_0226a2f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226a300(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226a30c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226a318(void*) { return false; }

extern "C" bool fn_0226a320(void*) { return false; }

extern "C" bool fn_0226a328(void* p) { return true; }

extern "C" bool fn_0226a330(void*, void*) { return true; }

extern "C" bool fn_0226a338(void* p) { return false; }

extern "C" bool fn_0226a340(void* p) { return false; }

extern "C" bool fn_0226a348(void*) { return true; }

extern "C" void fn_0226a350(void*) {}

extern "C" void* fn_0226a354(void*, void*) { return 0; }

extern "C" int fn_0226a35c(const void*) { return 0; }

extern "C" bool fn_0226a364(void*, void*, void*) { return true; }

extern "C" void* fn_0226a36c(const void*) { return 0; }

extern "C" bool fn_0226a374(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226a388(void*) {}

extern "C" void* fn_0226a38c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226a394(void*, const void*) { return true; }

extern "C" const float data_100672f0;

extern "C" float fn_0226a39c(void* p) { return data_100672f0; }

extern "C" void fn_0226a4e8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}
