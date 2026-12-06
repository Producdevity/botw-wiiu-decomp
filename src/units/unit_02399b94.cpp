#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0239978c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100989a4[];

extern "C" void* fn_023997e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100989a4;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_02399850(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023998a4(void*, void*) { return true; }

namespace {
struct TargetHandleOwner {
    char unknown_0[0x10];
    void** target;
    int value_14;
};
} // namespace

extern "C" void fn_0307d8d4(void*);

extern "C" void fn_03080a14(int, void*);

extern "C" void fn_023998ac(void* object) {
    if (static_cast<TargetHandleOwner*>(object)->target != 0) {
        fn_03080a14(0x21, 0);
        fn_0307d8d4(*static_cast<TargetHandleOwner*>(object)->target);
    }
    static_cast<TargetHandleOwner*>(object)->value_14 = 0;
}

extern "C" void fn_02399a28(void*) {}

extern "C" bool fn_02399dbc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_02399e00(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02399e0c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02399e18(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02399e24(void*) { return false; }

extern "C" bool fn_02399e2c(void*) { return false; }

extern "C" bool fn_02399e34(void* p) { return true; }

extern "C" bool fn_02399e3c(void* p) { return false; }

extern "C" bool fn_02399e44(void* p) { return false; }

extern "C" bool fn_02399e4c(void*) { return true; }

extern "C" void fn_02399e54(void*) {}

extern "C" void* fn_02399e58(void*, void*) { return 0; }

extern "C" int fn_02399e60(const void*) { return 0; }

extern "C" bool fn_02399e68(void*, void*, void*) { return true; }

extern "C" void* fn_02399e70(const void*) { return 0; }

extern "C" bool fn_02399e78(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02399e8c(void*) {}

extern "C" void* fn_02399e90(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239a028(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a414, data_1048a418, data_10098970, Token,
                            data_10485ed4, data_10486d3c, data_10098960, Token, data_10485ed0,
                            data_10486d38, data_10098950);

extern "C" bool fn_0239a030(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
