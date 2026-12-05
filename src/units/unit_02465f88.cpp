#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02466430(void* object, unsigned flags);

extern "C" void fn_024658d4(void* object, unsigned flags) {
    teardown::destroy<fn_02466430, 0, 0>(object, flags);
}

extern "C" bool fn_02465fdc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02466020(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0246602c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02466038(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02466044(void* p) { return false; }

extern "C" bool fn_0246604c(void* p) { return false; }

extern "C" bool fn_02466054(void* p) { return true; }

extern "C" bool fn_0246605c(void* p) { return false; }

extern "C" bool fn_02466064(void* p) { return false; }

extern "C" bool fn_0246606c(void* p) { return true; }

extern "C" void* fn_02466078(void*, void*) { return 0; }

extern "C" int fn_02466080(const void*) { return 0; }

extern "C" bool fn_02466088(void* p) { return true; }

extern "C" void* fn_02466090(const void*) { return 0; }

extern "C" bool fn_02466098(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024660ac(void*) {}

extern "C" void* fn_024660b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02466248(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048b014, data_1048b010, data_100bcd2c, Pointer,
                            data_1048b000, data_1048b004, data_100bcd1c, Pointer, data_10485ed4,
                            data_10486d3c, data_100bcd0c, Pointer, data_10485ed0, data_10486d38,
                            data_100bccfc);

extern "C" bool fn_02466250(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
