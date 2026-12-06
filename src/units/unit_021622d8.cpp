#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_023455c0(void*, const void*);

extern "C" unsigned char data_1003252c[];

extern "C" void* fn_02161de0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_023455c0(storage, arg);
    *(const void**)((char*)storage + 12) = data_1003252c;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02161e44(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02161e98(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" void fn_02345624(void*, void*);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" f32 data_1003251c;

extern "C" s32 data_10032520;

extern "C" void fn_02161ea0(void* object, void* context) {
    fn_02345624(object, context);
    fn_037946f0(object, (s32)&data_10032520, 0, 0, 0, data_1003251c);
}

extern "C" void fn_0234565c(void*);

extern "C" void fn_02161ef0(int value) { fn_0234565c((void*)value); }

extern "C" void fn_023fec98(void* object);

extern "C" void fn_02161ef4(void* object) { fn_023fec98(object); }

extern "C" bool fn_02161efc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02161f08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02161f14(void* p) { return false; }

extern "C" bool fn_02161f1c(void* p) { return false; }

extern "C" bool fn_02161f24(void* p) { return true; }

extern "C" bool fn_02161f2c(void* p) { return false; }

extern "C" bool fn_02161f34(void* p) { return false; }

extern "C" bool fn_02161f3c(void* p) { return true; }

extern "C" void* fn_02161f48(void*, void*) { return 0; }

extern "C" int fn_02161f50(const void*) { return 0; }

extern "C" bool fn_02161f58(void* p) { return true; }

extern "C" void* fn_02161f60(const void*) { return 0; }

extern "C" bool fn_02161f68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02161f7c(void*) {}

extern "C" void* fn_02161f80(const void*, unsigned int) { return 0; }

extern "C" bool fn_02161f88(void*, const void*) { return true; }

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10032850[];

extern "C" void* fn_02162160(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10032850;
    return storage;
}

extern "C" void fn_021621c4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02162218(void*, void*) { return true; }

typedef unsigned char u8;

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_030ea2e0(void*);

extern "C" int data_1046d3ac;

namespace {
struct ByteFlagsOwner {
    char unknown_0[0xB];
    u8 flags;
};
} // namespace

extern "C" void fn_02162220(void* object) {
    if (data_1046d3ac == 0) {
        fn_030ea2e0(object);
        static_cast<ByteFlagsOwner*>(object)->flags |= 4;
        return;
    }
    fn_030ea2cc(object);
    static_cast<ByteFlagsOwner*>(object)->flags |= 4;
}

extern "C" void fn_021622d0(void*) {}

extern "C" bool fn_021629f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021629fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02162a08(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02162a14(void*) { return false; }

extern "C" bool fn_02162a1c(void*) { return false; }

extern "C" bool fn_02162a24(void* p) { return true; }

extern "C" bool fn_02162a2c(void* p) { return false; }

extern "C" bool fn_02162a34(void* p) { return false; }

extern "C" bool fn_02162a3c(void*) { return true; }

extern "C" void fn_02162a44(void*) {}

extern "C" void* fn_02162a48(void*, void*) { return 0; }

extern "C" int fn_02162a50(const void*) { return 0; }

extern "C" bool fn_02162a58(void*, void*, void*) { return true; }

extern "C" void* fn_02162a60(const void*) { return 0; }

extern "C" bool fn_02162a68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02162a7c(void*) {}

extern "C" void* fn_02162a80(const void*, unsigned int) { return 0; }

extern "C" bool fn_02162a88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487f08, data_10487f0c, data_1003264c, Token,
                            data_10485ed4, data_10486d3c, data_1003263c, Token, data_10485ed0,
                            data_10486d38, data_1003262c);

extern "C" bool fn_02162a90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
