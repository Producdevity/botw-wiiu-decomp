#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02077430(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02077bd4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02077c18(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02077c24(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02077c30(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02077c3c(void*) { return false; }

extern "C" bool fn_02077c44(void*) { return false; }

extern "C" bool fn_02077c4c(void*) { return true; }

extern "C" bool fn_02077c54(void*) { return false; }

extern "C" bool fn_02077c5c(void*) { return false; }

extern "C" bool fn_02077c64(void*) { return true; }

extern "C" void* fn_02077c70(void*, void*) { return 0; }

extern "C" int fn_02077c78(const void*) { return 0; }

extern "C" bool fn_02077c80(void*) { return true; }

extern "C" void* fn_02077c88(const void*) { return 0; }

extern "C" bool fn_02077c90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02077ca4(void*) {}

extern "C" void* fn_02077ca8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02077e40(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486ef4, data_10486ef8, data_1000d384, Token,
                            data_10485ed4, data_10486d3c, data_1000d374, Token, data_10485ed0,
                            data_10486d38, data_1000d364);

extern "C" bool fn_02077e48(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
