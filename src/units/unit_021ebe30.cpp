#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_021eb454(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021eb51c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021eb570(void* p) { return true; }

extern "C" void fn_021eb578(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" void fn_021eb588(void* context);

extern "C" void fn_021eb800(void* context);

extern "C" void fn_021eb93c(void* context) {
    __schedule_barrier();
    fn_021eb588(context);
    fn_021eb800(context);
}

extern "C" bool fn_021ebea4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021ebee8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ebef4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ebf00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ebf0c(void* p) { return false; }

extern "C" bool fn_021ebf14(void* p) { return false; }

extern "C" bool fn_021ebf1c(void* p) { return true; }

extern "C" bool fn_021ebf24(void* p) { return false; }

extern "C" bool fn_021ebf2c(void* p) { return false; }

extern "C" bool fn_021ebf34(void* p) { return true; }

extern "C" void* fn_021ebf40(void*, void*) { return 0; }

extern "C" int fn_021ebf48(const void*) { return 0; }

extern "C" bool fn_021ebf50(void* p) { return true; }

extern "C" void* fn_021ebf58(const void*) { return 0; }

extern "C" bool fn_021ebf60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ebf74(void*) {}

extern "C" void* fn_021ebf78(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ec110(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104888a0, data_1048889c, data_1004d0ec, Token,
                            data_10485ed4, data_10486d3c, data_1004d0dc, Token, data_10485ed0,
                            data_10486d38, data_1004d0cc);

extern "C" bool fn_021ec118(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
