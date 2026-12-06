#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009a58c[];

extern "C" void* fn_023a1bec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009a58c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a1c5c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef unsigned char u8;

typedef int s32;

extern "C" void fn_02e84e80(int);

extern "C" void fn_02e858cc(int);

namespace {
struct SourcePairOwner {
    char unknown_0[0x10];
    u8* first;
    u8* second;
};
} // namespace

extern "C" s32 fn_023a1cb0(void* object) {
    u8* firstSource;
    u8* secondSource;
    u8 first;
    u8 second;

    firstSource = static_cast<SourcePairOwner*>(object)->first;
    first = 0;
    if (firstSource != 0) {
        first = *firstSource;
    }
    fn_02e84e80((s32)first);
    secondSource = static_cast<SourcePairOwner*>(object)->second;
    second = 0;
    if (secondSource != 0) {
        second = *secondSource;
    }
    fn_02e858cc((s32)second);
    return 1;
}

extern "C" bool fn_023a1d0c(void*, void*) { return true; }

extern "C" unsigned data_104bf56c;

extern "C" float data_104bf570;

extern "C" float data_104bf574;

extern "C" unsigned data_104bf578;

extern "C" const float data_1009a584;

extern "C" const float data_1009a588;

extern "C" void fn_023a1f78() {
    data_104bf56c = 0;
    data_104bf570 = data_1009a584;
    data_104bf574 = data_1009a588;
    data_104bf578 = 0x8004efu;
}

extern "C" bool fn_023a1fb8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023a1ffc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a2008(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a2014(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a2020(void*) { return false; }

extern "C" bool fn_023a2028(void*) { return false; }

extern "C" void fn_023a2034(void*) {}

extern "C" bool fn_023a2038(void* p) { return false; }

extern "C" bool fn_023a2040(void* p) { return false; }

extern "C" bool fn_023a2048(void*) { return true; }

extern "C" void fn_023a2050(void*) {}

extern "C" void* fn_023a2054(void*, void*) { return 0; }

extern "C" int fn_023a205c(const void*) { return 0; }

extern "C" bool fn_023a2064(void*, void*, void*) { return true; }

extern "C" void* fn_023a206c(const void*) { return 0; }

extern "C" bool fn_023a2074(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a2088(void*) {}

extern "C" void* fn_023a208c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a2228(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4a4, data_1048a4a8, data_1009a55c, Token,
                            data_10485ed4, data_10486d3c, data_1009a54c, Token, data_10485ed0,
                            data_10486d38, data_1009a53c);

extern "C" bool fn_023a2230(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
