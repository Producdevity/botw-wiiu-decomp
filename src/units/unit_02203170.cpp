#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02202d38(void* p) { return true; }

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02202dd4(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" bool fn_022031c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02203208(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02203214(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02203220(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220322c(void* p) { return false; }

extern "C" bool fn_02203234(void* p) { return false; }

extern "C" bool fn_0220323c(void* p) { return true; }

extern "C" bool fn_02203244(void* p) { return false; }

extern "C" bool fn_0220324c(void* p) { return false; }

extern "C" bool fn_02203254(void* p) { return true; }

extern "C" void* fn_02203260(void*, void*) { return 0; }

extern "C" int fn_02203268(const void*) { return 0; }

extern "C" bool fn_02203270(void* p) { return true; }

extern "C" void* fn_02203278(const void*) { return 0; }

extern "C" bool fn_02203280(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02203294(void*) {}

extern "C" void* fn_02203298(const void*, unsigned int) { return 0; }

extern "C" bool fn_02203430(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488a98, data_10488a94, data_100520cc, Pointer,
                            data_10487c80, data_10487c84, data_100520bc, Pointer, data_10485ed4,
                            data_10486d3c, data_100520ac, Pointer, data_10485ed0, data_10486d38,
                            data_1005209c);

extern "C" bool fn_02203438(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
