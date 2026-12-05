#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02372ac0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02372b14(const unsigned char*) { return false; }

extern "C" void fn_02372bc4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02372c18(void* p) { return true; }

extern "C" bool fn_02373e20(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02373e64(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02373ea8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02373eb4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02373ec0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02373ecc(void* p) { return false; }

extern "C" bool fn_02373ed4(void* p) { return false; }

extern "C" bool fn_02373edc(void* p) { return true; }

extern "C" bool fn_02373ee4(void* p) { return false; }

extern "C" bool fn_02373eec(void* p) { return false; }

extern "C" bool fn_02373ef4(void* p) { return true; }

extern "C" void* fn_02373f00(void*, void*) { return 0; }

extern "C" int fn_02373f08(const void*) { return 0; }

extern "C" bool fn_02373f10(void* p) { return true; }

extern "C" void* fn_02373f18(const void*) { return 0; }

extern "C" bool fn_02373f20(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02373f34(void*) {}

extern "C" void* fn_02373f38(const void*, unsigned int) { return 0; }

extern "C" bool fn_02374260(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a21c, data_1048a218, data_100925b4, Token,
                            data_10485ed4, data_10486d3c, data_100925a4, Token, data_10485ed0,
                            data_10486d38, data_10092594);

extern "C" bool fn_02374268(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
