#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021eeec4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021eef18(void* p) { return true; }

typedef int s32;

extern "C" void fn_0359bb54(void*, void*, void*);

extern "C" s32 data_1004e1c0;

extern "C" void fn_021efa54(void** object) {
    struct {
        s32 first;
        s32 second;
    } args;
    void* target = *object;
    if (target != 0) {
        args.first = 0;
        args.second = 0;
        fn_0359bb54(target, &data_1004e1c0, &args);
    }
}

extern "C" bool fn_021f056c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_021f05b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021f05bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021f05c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021f05d4(void* p) { return false; }

extern "C" bool fn_021f05dc(void* p) { return false; }

extern "C" bool fn_021f05e4(void* p) { return true; }

extern "C" bool fn_021f05ec(void* p) { return false; }

extern "C" bool fn_021f05f4(void* p) { return false; }

extern "C" bool fn_021f05fc(void* p) { return true; }

extern "C" void* fn_021f0608(void*, void*) { return 0; }

extern "C" int fn_021f0610(const void*) { return 0; }

extern "C" bool fn_021f0618(void* p) { return true; }

extern "C" void* fn_021f0620(const void*) { return 0; }

extern "C" bool fn_021f0628(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021f063c(void*) {}

extern "C" void* fn_021f0640(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f07d8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488934, data_10488930, data_1004e188, Token,
                            data_10485ed4, data_10486d3c, data_1004e178, Token, data_10485ed0,
                            data_10486d38, data_1004e168);

extern "C" bool fn_021f07e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
