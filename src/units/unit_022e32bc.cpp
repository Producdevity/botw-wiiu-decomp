#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022e4468(void*, const void*);

extern "C" unsigned char data_10078fdc[];

extern "C" void* fn_022e0f80(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(120);
        if (!storage)
            return storage;
    }
    fn_022e4468(storage, arg);
    *(const void**)((char*)storage + 12) = data_10078fdc;
    return storage;
}

extern "C" void fn_022e44cc(void* object, unsigned flags);

extern "C" void fn_022e0fe4(void* object, unsigned flags) {
    teardown::destroy<fn_022e44cc, 0, 0>(object, flags);
}

extern "C" bool fn_022e10a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e10b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e10bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e10c8(void*) { return false; }

extern "C" bool fn_022e10d0(void*) { return false; }

extern "C" bool fn_022e10d8(void* p) { return true; }

extern "C" bool fn_022e10e0(void* p) { return false; }

extern "C" bool fn_022e10e8(void* p) { return false; }

extern "C" bool fn_022e10f0(void*) { return true; }

extern "C" void fn_022e10f8(void*) {}

extern "C" void* fn_022e10fc(void*, void*) { return 0; }

extern "C" int fn_022e1104(const void*) { return 0; }

extern "C" bool fn_022e110c(void*, void*, void*) { return true; }

extern "C" void* fn_022e1114(const void*) { return 0; }

extern "C" bool fn_022e111c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e1130(void*) {}

extern "C" void* fn_022e1134(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e113c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489964, data_10489968, data_10078fcc, Pointer,
                            data_1048995c, data_10489960, data_10078fbc, Pointer, data_1048994c,
                            data_10489950, data_10078fac, Token, data_10485ed4, data_10486d3c,
                            data_10078f9c, Token, data_10485ed0, data_10486d38, data_10078f8c);

extern "C" bool fn_022e1144(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" int data_10079138;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_022e15e8(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_022e129c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(220);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_022e15e8(storage, a);
    *(const void**)((char*)storage + 12) = &data_10079138;
    void* member = (char*)storage + 212;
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

typedef int s32;

extern "C" void fn_022e2a7c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10079130;

namespace {
struct MemberPairBinder {
    unsigned char unknown_0[0xD4];
    unsigned char member_d4[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_022e139c(void* object) {
    TypeRecord record;

    fn_022e2a7c(object);
    record.base = &data_10263910;
    record.type = &data_10079130;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_d4, &record.type);
}

extern "C" bool fn_022e13f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e13fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e1408(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e1414(void* p) { return false; }

extern "C" bool fn_022e141c(void* p) { return false; }

extern "C" bool fn_022e1424(void* p) { return true; }

extern "C" bool fn_022e142c(void* p) { return false; }

extern "C" bool fn_022e1434(void* p) { return false; }

extern "C" bool fn_022e143c(void* p) { return true; }

extern "C" void* fn_022e1448(void*, void*) { return 0; }

extern "C" int fn_022e1450(const void*) { return 0; }

extern "C" bool fn_022e1458(void* p) { return true; }

extern "C" void* fn_022e1460(const void*) { return 0; }

extern "C" bool fn_022e1468(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e147c(void*) {}

extern "C" void* fn_022e1480(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e1488(void*, const void*) { return true; }

extern "C" void fn_022e176c(void* object, unsigned flags);

extern "C" void fn_022e1594(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022e176c, 0, 0>(object, release_flags);
}

extern "C" void* fn_022e3330(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_022e335c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022e33a0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e33ac(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e33b8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e33c4(void* p) { return false; }

extern "C" bool fn_022e33cc(void* p) { return false; }

extern "C" bool fn_022e33d4(void* p) { return true; }

extern "C" bool fn_022e33dc(void* p) { return false; }

extern "C" bool fn_022e33e4(void* p) { return false; }

extern "C" bool fn_022e33ec(void* p) { return true; }

extern "C" void* fn_022e33f8(void*, void*) { return 0; }

extern "C" int fn_022e3400(const void*) { return 0; }

extern "C" bool fn_022e3408(void* p) { return true; }

extern "C" void* fn_022e3410(const void*) { return 0; }

extern "C" bool fn_022e3418(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e342c(void*) {}

extern "C" void* fn_022e3430(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e35c8(void*, const void*) { return true; }

extern "C" void fn_022e3704(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
