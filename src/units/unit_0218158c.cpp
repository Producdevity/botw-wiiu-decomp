#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10038348;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023fe8ec(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_0218136c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023fe8ec(storage, a);
    *(const void**)((char*)storage + 12) = &data_10038348;
    void* member = (char*)storage + 24;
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

extern "C" bool fn_02181400(void* p) { return true; }

extern "C" void fn_023fec98(void* object);

extern "C" void fn_02181534(void* object) { fn_023fec98(object); }

typedef int s32;

extern "C" void fn_023fea2c(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_1003832c;

namespace {
struct MemberPairBinder {
    char unknown_0[0x18];
    char member_18[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02181538(void* object) {
    Pair pair;

    fn_023fea2c(object);
    pair.second = &data_10263910;
    pair.first = &data_1003832c;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_18, &pair.first);
}

extern "C" bool fn_021817b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021817c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021817cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021817d8(void* p) { return false; }

extern "C" bool fn_021817e0(void* p) { return false; }

extern "C" bool fn_021817e8(void* p) { return true; }

extern "C" bool fn_021817f0(void* p) { return false; }

extern "C" bool fn_021817f8(void* p) { return false; }

extern "C" bool fn_02181800(void* p) { return true; }

extern "C" void* fn_0218180c(void*, void*) { return 0; }

extern "C" int fn_02181814(const void*) { return 0; }

extern "C" bool fn_0218181c(void* p) { return true; }

extern "C" void* fn_02181824(const void*) { return 0; }

extern "C" bool fn_0218182c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02181840(void*) {}

extern "C" void* fn_02181844(const void*, unsigned int) { return 0; }

extern "C" bool fn_0218184c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487b30, data_10487b34, data_100382e8, Pointer,
                            data_10487388, data_10487384, data_100382d8, Pointer, data_10487130,
                            data_10487158, data_100382c8, Token, data_10485ed4, data_10486d3c,
                            data_100382b8, Token, data_10485ed0, data_10486d38, data_100382a8);

extern "C" bool fn_02181854(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
