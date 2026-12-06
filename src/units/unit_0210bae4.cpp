#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02108060(void*, const void*);

extern "C" unsigned char data_10022848[];

extern "C" void* fn_02109378(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(148);
        if (!storage)
            return storage;
    }
    fn_02108060(storage, arg);
    *(const void**)((char*)storage + 12) = data_10022848;
    return storage;
}

extern "C" void fn_02108130(void* object, unsigned flags);

extern "C" void fn_021093dc(void* object, unsigned flags) {
    teardown::destroy<fn_02108130, 0, 0>(object, flags);
}

typedef int s32;

typedef float f32;

extern "C" void fn_021081b8(void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_10022838;

extern "C" s32 data_1002283c;

extern "C" void fn_02109430(void* object) {
    fn_021081b8(object);
    fn_037946f0(object, (s32)&data_1002283c, 1, 0, 0, data_10022838);
}

extern "C" bool fn_02109480(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210948c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02109498(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021094a4(void*) { return false; }

extern "C" bool fn_021094ac(void*) { return false; }

extern "C" bool fn_021094b4(void* p) { return true; }

extern "C" bool fn_021094bc(void* p) { return false; }

extern "C" bool fn_021094c4(void* p) { return false; }

extern "C" bool fn_021094cc(void*) { return true; }

extern "C" void fn_021094d4(void*) {}

extern "C" void* fn_021094d8(void*, void*) { return 0; }

extern "C" int fn_021094e0(const void*) { return 0; }

extern "C" bool fn_021094e8(void*, void*, void*) { return true; }

extern "C" void* fn_021094f0(const void*) { return 0; }

extern "C" bool fn_021094f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210950c(void*) {}

extern "C" void* fn_02109510(const void*, unsigned int) { return 0; }

extern "C" bool fn_02109518(void*, const void*) { return true; }

extern "C" float fn_02109520(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN7(BattleCloseExplosivesAvoidRunRuntimeType, Token, data_104878bc,
                            data_104878c0, data_10022828, Token, data_104878b0, data_104878ac,
                            data_10022818, Pointer, data_104878a8, data_104878a4, data_10022808,
                            Token, data_104877a8, data_104877a4, data_100227f8, Token,
                            data_104877a0, data_1048779c, data_100227e8, Pointer, data_10485ed4,
                            data_10486d3c, data_100227d8, Token, data_10485ed0, data_10486d38,
                            data_100227c8);

extern "C" bool fn_0210952c(const void*, const RuntimeTag* other) {
    return BattleCloseExplosivesAvoidRunRuntimeType::isDerivedFrom(other);
}

extern "C" void* fn_0210da34(void*, const void*);

extern "C" unsigned char data_100229f8[];

extern "C" void* fn_021096f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_0210da34(storage, arg);
    *(const void**)((char*)storage + 12) = data_100229f8;
    return storage;
}

extern "C" void fn_020f4538(void* object, unsigned flags);

extern "C" void fn_02109754(void* object, unsigned flags) {
    teardown::destroy<fn_020f4538, 0, 0>(object, flags);
}

extern "C" void fn_0210da9c(void*);

extern "C" f32 data_100229e8;

extern "C" s32 data_100229ec;

extern "C" void fn_021097a8(void* object) {
    fn_0210da9c(object);
    fn_037946f0(object, (s32)&data_100229ec, 1, 0, 0, data_100229e8);
}

extern "C" bool fn_021097f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02109804(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02109810(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210981c(void*) { return false; }

extern "C" bool fn_02109824(void*) { return false; }

extern "C" bool fn_0210982c(void* p) { return true; }

extern "C" bool fn_02109834(void* p) { return false; }

extern "C" bool fn_0210983c(void* p) { return false; }

extern "C" bool fn_02109844(void*) { return true; }

extern "C" void fn_0210984c(void*) {}

extern "C" void* fn_02109850(void*, void*) { return 0; }

extern "C" int fn_02109858(const void*) { return 0; }

extern "C" bool fn_02109860(void*, void*, void*) { return true; }

extern "C" void* fn_02109868(const void*) { return 0; }

extern "C" bool fn_02109870(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02109884(void*) {}

extern "C" void* fn_02109888(const void*, unsigned int) { return 0; }

extern "C" bool fn_02109890(void*, const void*) { return true; }

extern "C" float fn_02109898(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" unsigned char data_10022ba8[];

extern "C" void* fn_02109a24(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_0210da34(storage, arg);
    *(const void**)((char*)storage + 12) = data_10022ba8;
    return storage;
}

extern "C" f32 data_10022b98;

extern "C" s32 data_10022b9c;

extern "C" void fn_02109a8c(void* object) {
    fn_0210da9c(object);
    fn_037946f0(object, (s32)&data_10022b9c, 1, 0, 0, data_10022b98);
}

extern "C" bool fn_02109ae8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02109af4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02109b00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02109b0c(void*) { return false; }

extern "C" bool fn_02109b14(void*) { return false; }

extern "C" bool fn_02109b1c(void* p) { return true; }

extern "C" bool fn_02109b24(void* p) { return false; }

extern "C" bool fn_02109b2c(void* p) { return false; }

extern "C" bool fn_02109b34(void*) { return true; }

extern "C" void fn_02109b3c(void*) {}

extern "C" void* fn_02109b40(void*, void*) { return 0; }

extern "C" int fn_02109b48(const void*) { return 0; }

extern "C" bool fn_02109b50(void*, void*, void*) { return true; }

extern "C" void* fn_02109b58(const void*) { return 0; }

extern "C" bool fn_02109b60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02109b74(void*) {}

extern "C" void* fn_02109b78(const void*, unsigned int) { return 0; }

extern "C" bool fn_02109b80(void*, const void*) { return true; }

extern "C" float fn_02109b88(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_02109d14(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020f4538, 0, 0>(object, release_flags);
}

extern "C" int data_10022d34;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0210a0ac(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02109d68(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(176);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0210a0ac(storage, a);
    *(const void**)((char*)storage + 12) = &data_10022d34;
    void* member = (char*)storage + 168;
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

extern "C" void fn_0210a1a0(void* object, unsigned flags);

extern "C" void fn_02109dfc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0210a1a0, 0, 0>(object, release_flags);
}

extern "C" void fn_0210b858(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10022d2c;

namespace {
struct MemberPairBinder {
    char unknown_0[0xA8];
    char member_a8[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02109ebc(void* object) {
    Pair pair;

    fn_0210b858(object);
    pair.second = &data_10263910;
    pair.first = &data_10022d2c;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_a8, &pair.first);
}

extern "C" bool fn_02109f10(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02109f1c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02109f28(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02109f34(void* p) { return false; }

extern "C" bool fn_02109f3c(void* p) { return false; }

extern "C" bool fn_02109f44(void* p) { return true; }

extern "C" bool fn_02109f4c(void* p) { return false; }

extern "C" bool fn_02109f54(void* p) { return false; }

extern "C" bool fn_02109f5c(void* p) { return true; }

extern "C" void* fn_02109f68(void*, void*) { return 0; }

extern "C" int fn_02109f70(const void*) { return 0; }

extern "C" bool fn_02109f78(void* p) { return true; }

extern "C" void* fn_02109f80(const void*) { return 0; }

extern "C" bool fn_02109f88(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02109f9c(void*) {}

extern "C" void* fn_02109fa0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02109fa8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104878dc, data_104878e0, data_10022d18, Pointer,
                            data_104878d4, data_104878d8, data_10022d08, Pointer, data_10485ed4,
                            data_10486d3c, data_10022cf8, Pointer, data_10485ed0, data_10486d38,
                            data_10022ce8);

extern "C" bool fn_02109fb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_02b14d4c(void* object, unsigned flags);

extern "C" void fn_02b61568(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0210a1a0(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b14d4c((char*)object + 148, 2U);
        fn_02b61568((char*)object + 140, 2U);
        fn_030eb73c((char*)object + 4, 2);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_0210a20c(void* p) { return true; }

extern "C" bool fn_0210bb58(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0210bb9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0210bba8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0210bbb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0210bbc0(void* p) { return false; }

extern "C" bool fn_0210bbc8(void* p) { return false; }

extern "C" bool fn_0210bbd0(void* p) { return true; }

extern "C" bool fn_0210bbd8(void* p) { return false; }

extern "C" bool fn_0210bbe0(void* p) { return false; }

extern "C" bool fn_0210bbe8(void* p) { return true; }

extern "C" void* fn_0210bbf4(void*, void*) { return 0; }

extern "C" int fn_0210bbfc(const void*) { return 0; }

extern "C" bool fn_0210bc04(void* p) { return true; }

extern "C" void* fn_0210bc0c(const void*) { return 0; }

extern "C" bool fn_0210bc14(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0210bc28(void*) {}

extern "C" void* fn_0210bc2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0210bdc4(void*, const void*) { return true; }
