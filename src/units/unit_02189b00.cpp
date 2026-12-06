#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_10039bec;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_02188fa4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021898f8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02188fa4(storage, a);
    *(const void**)((char*)storage + 12) = &data_10039bec;
    void* member = (char*)storage + 20;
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

extern "C" void fn_02189010(void* object, unsigned flags);

extern "C" void fn_0218998c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02189010, 0, 0>(object, release_flags);
}

extern "C" void fn_021893a0(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_02189a5c(void* object) {
    fn_021893a0(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

typedef int s32;

extern "C" void fn_02189484(void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" s32 data_10039bdc;

namespace {
struct MemberPairBinder {
    char unknown_0[0x14];
    char member_14[1];
};

struct Pair {
    const void* first;
    const void* second;
};
} // namespace

extern "C" void fn_02189aac(void* object) {
    Pair pair;

    fn_02189484(object);
    pair.second = &data_10263910;
    pair.first = &data_10039bdc;
    fn_030e9aa8(object, static_cast<MemberPairBinder*>(object)->member_14, &pair.first);
}

extern "C" unsigned data_104a6210;

extern "C" float data_104a6214;

extern "C" float data_104a6218;

extern "C" unsigned data_104a621c;

extern "C" const float data_10039be4;

extern "C" const float data_10039be8;

extern "C" void fn_02189b00() {
    data_104a6210 = 0;
    data_104a6214 = data_10039be4;
    data_104a6218 = data_10039be8;
    data_104a621c = 0x8004efu;
}

extern "C" bool fn_02189b40(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02189b4c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02189b58(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02189b64(void* p) { return false; }

extern "C" bool fn_02189b6c(void* p) { return false; }

extern "C" bool fn_02189b74(void* p) { return true; }

extern "C" bool fn_02189b7c(void* p) { return false; }

extern "C" bool fn_02189b84(void* p) { return false; }

extern "C" bool fn_02189b8c(void* p) { return true; }

extern "C" void* fn_02189b98(void*, void*) { return 0; }

extern "C" int fn_02189ba0(const void*) { return 0; }

extern "C" bool fn_02189ba8(void* p) { return true; }

extern "C" void* fn_02189bb0(const void*) { return 0; }

extern "C" bool fn_02189bb8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02189bcc(void*) {}

extern "C" void* fn_02189bd0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02189bd8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104881c0, data_104881c4, data_10039bc8, Pointer,
                            data_104881b4, data_104881b0, data_10039bb8, Pointer, data_10485ed4,
                            data_10486d3c, data_10039ba8, Pointer, data_10485ed0, data_10486d38,
                            data_10039b98);

extern "C" bool fn_02189be0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
