#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0225947c(void*, const void*);

extern "C" unsigned char data_10063b14[];

extern "C" void* fn_022590f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    fn_0225947c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10063b14;
    return storage;
}

extern "C" void fn_022594e8(void* object, unsigned flags);

extern "C" void fn_02259158(void* object, unsigned flags) {
    teardown::destroy<fn_022594e8, 0, 0>(object, flags);
}

typedef int s32;

typedef float f32;

extern "C" void fn_02259540(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10063b0c;

extern "C" s32 data_10063b10;

extern "C" void fn_022591b0(void* object) {
    fn_02259540(object);
    fn_037946f0(object, (s32)&data_10063b10, 1, 0, 0, data_10063b0c);
}

extern "C" bool fn_0225920c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02259218(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02259224(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02259230(void*) { return false; }

extern "C" bool fn_02259238(void*) { return false; }

extern "C" bool fn_02259240(void* p) { return true; }

extern "C" bool fn_02259248(void* p) { return false; }

extern "C" bool fn_02259250(void* p) { return false; }

extern "C" bool fn_02259258(void*) { return true; }

extern "C" void fn_02259260(void*) {}

extern "C" void* fn_02259264(void*, void*) { return 0; }

extern "C" int fn_0225926c(const void*) { return 0; }

extern "C" bool fn_02259274(void*, void*, void*) { return true; }

extern "C" void* fn_0225927c(const void*) { return 0; }

extern "C" bool fn_02259284(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02259298(void*) {}

extern "C" void* fn_0225929c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022592a4(void*, const void*) { return true; }

extern "C" float fn_022592ac(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022592b8, Token, data_104890e0, data_104890e4,
                            data_10063afc, Token, data_104890d8, data_104890dc, data_10063aec,
                            Pointer, data_104878a8, data_104878a4, data_10063adc, Token,
                            data_104877a8, data_104877a4, data_10063acc, Token, data_104877a0,
                            data_1048779c, data_10063abc, Pointer, data_10485ed4, data_10486d3c,
                            data_10063aac, Token, data_10485ed0, data_10486d38, data_10063a9c);

extern "C" bool fn_022592b8(const void*, const RuntimeTag* other) {
    return RuntimeType_022592b8::isDerivedFrom(other);
}

extern "C" void* fn_0210da34(void*, const void*);

extern "C" unsigned char data_10063cc4[];

extern "C" void* fn_0225947c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0210da34(storage, a);
    *(const void**)((char*)storage + 12) = data_10063cc4;
    *(unsigned*)((char*)storage + 120) = 0;
    return storage;
}

extern "C" void fn_020f4538(void* object, unsigned flags);

extern "C" void fn_022594e8(void* object, unsigned flags) {
    teardown::destroy<fn_020f4538, 0, 0>(object, flags);
}

extern "C" void fn_020f464c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10063cb4;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0x78];
    unsigned char member_78[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0225954c(void* object) {
    TypeRecord record;

    fn_020f464c(object);
    record.base = &data_10263910;
    record.type = &data_10063cb4;
    fn_030e9be0(object, static_cast<MemberPairBinder*>(object)->member_78, &record.type);
}

extern "C" bool fn_022595a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022595ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022595b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022595c4(void* p) { return false; }

extern "C" bool fn_022595cc(void* p) { return false; }

extern "C" bool fn_022595d4(void* p) { return true; }

extern "C" bool fn_022595dc(void* p) { return false; }

extern "C" bool fn_022595e4(void* p) { return false; }

extern "C" bool fn_022595ec(void* p) { return true; }

extern "C" void* fn_022595f8(void*, void*) { return 0; }

extern "C" int fn_02259600(const void*) { return 0; }

extern "C" bool fn_02259608(void* p) { return true; }

extern "C" void* fn_02259610(const void*) { return 0; }

extern "C" bool fn_02259618(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225962c(void*) {}

extern "C" void* fn_02259630(const void*, unsigned int) { return 0; }

extern "C" bool fn_02259638(void*, const void*) { return true; }

extern "C" float fn_02259640(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" unsigned char data_10063e84[];

extern "C" void* fn_022597cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(124);
        if (!storage)
            return storage;
    }
    fn_0225947c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10063e84;
    return storage;
}

extern "C" void fn_02259830(void* object, unsigned flags) {
    teardown::destroy<fn_022594e8, 0, 0>(object, flags);
}

extern "C" f32 data_10063e74;

extern "C" s32 data_10063e78;

extern "C" void fn_02259888(void* object) {
    fn_02259540(object);
    fn_037946f0(object, (s32)&data_10063e78, 1, 0, 0, data_10063e74);
}

extern "C" bool fn_022598e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022598f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022598fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02259908(void*) { return false; }

extern "C" bool fn_02259910(void*) { return false; }

extern "C" bool fn_02259918(void* p) { return true; }

extern "C" bool fn_02259920(void* p) { return false; }

extern "C" bool fn_02259928(void* p) { return false; }

extern "C" bool fn_02259930(void*) { return true; }

extern "C" void fn_02259938(void*) {}

extern "C" void* fn_0225993c(void*, void*) { return 0; }

extern "C" int fn_02259944(const void*) { return 0; }

extern "C" bool fn_0225994c(void*, void*, void*) { return true; }

extern "C" void* fn_02259954(const void*) { return 0; }

extern "C" bool fn_0225995c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02259970(void*) {}

extern "C" void* fn_02259974(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225997c(void*, const void*) { return true; }

extern "C" float fn_02259984(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_02259990, Token, data_104890e8, data_104890ec,
                            data_10063e64, Token, data_104890d8, data_104890dc, data_10063e54,
                            Pointer, data_104878a8, data_104878a4, data_10063e44, Token,
                            data_104877a8, data_104877a4, data_10063e34, Token, data_104877a0,
                            data_1048779c, data_10063e24, Pointer, data_10485ed4, data_10486d3c,
                            data_10063e14, Token, data_10485ed0, data_10486d38, data_10063e04);

extern "C" bool fn_02259990(const void*, const RuntimeTag* other) {
    return RuntimeType_02259990::isDerivedFrom(other);
}

extern "C" void* fn_0213410c(void*, const void*);

extern "C" unsigned char data_100640a8[];

extern "C" void* fn_02259b54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(104);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0213410c(storage, a);
    *(const void**)((char*)storage + 12) = data_100640a8;
    *(unsigned*)((char*)storage + 100) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02259bc0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_02259c1c(void*, void*) { return true; }

extern "C" bool fn_0225a518(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225a524(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225a530(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225a53c(void*) { return false; }

extern "C" bool fn_0225a544(void*) { return false; }

extern "C" bool fn_0225a54c(void* p) { return true; }

extern "C" bool fn_0225a554(void* p) { return false; }

extern "C" bool fn_0225a55c(void* p) { return false; }

extern "C" bool fn_0225a564(void*) { return true; }

extern "C" void fn_0225a56c(void*) {}

extern "C" void* fn_0225a570(void*, void*) { return 0; }

extern "C" int fn_0225a578(const void*) { return 0; }

extern "C" bool fn_0225a580(void*, void*, void*) { return true; }

extern "C" void* fn_0225a588(const void*) { return 0; }

extern "C" bool fn_0225a590(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225a5a4(void*) {}

extern "C" void* fn_0225a5a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225a5b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104890f0, data_104890f4, data_10064014, Pointer,
                            data_10487b74, data_10487b70, data_10064004, Pointer, data_10487130,
                            data_10487158, data_10063ff4, Token, data_10485ed4, data_10486d3c,
                            data_10063fd4, Token, data_10485ed0, data_10486d38, data_10063fc4);

extern "C" bool fn_0225a5b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
