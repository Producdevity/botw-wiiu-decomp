#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_022befa0(void* p) { return *((unsigned char*)p + 94); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022befa8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_022bf118() { return 1; }

extern "C" int fn_02c1b6c0(void*, void*);

extern "C" int fn_022bfb50(void* object) { return fn_02c1b6c0(*(void**)object, 0); }

extern "C" bool fn_022bfbb0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022bfbf4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022bfc00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022bfc0c(void* p) { return false; }

extern "C" bool fn_022bfc14(void* p) { return false; }

extern "C" bool fn_022bfc1c(void* p) { return true; }

extern "C" bool fn_022bfc24(void* p) { return false; }

extern "C" bool fn_022bfc2c(void* p) { return false; }

extern "C" bool fn_022bfc34(void* p) { return true; }

extern "C" void* fn_022bfc40(void*, void*) { return 0; }

extern "C" int fn_022bfc48(const void*) { return 0; }

extern "C" bool fn_022bfc50(void* p) { return true; }

extern "C" void* fn_022bfc58(const void*) { return 0; }

extern "C" bool fn_022bfc60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022bfc74(void*) {}

extern "C" void* fn_022bfc78(const void*, unsigned int) { return 0; }

extern "C" bool fn_022bfe10(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489024, data_10489028, data_10074374, Token,
                            data_10485ed4, data_10486d3c, data_1007433c, Token, data_10485ed0,
                            data_10486d38, data_1007432c);

extern "C" bool fn_022bfe18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
