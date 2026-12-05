#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02378c50(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02378ca4(void* p) { return true; }

extern "C" bool fn_02379b3c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02379b80(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02379bc4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02379bd0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02379bdc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02379be8(void* p) { return false; }

extern "C" bool fn_02379bf0(void* p) { return false; }

extern "C" bool fn_02379bf8(void* p) { return true; }

extern "C" bool fn_02379c00(void* p) { return false; }

extern "C" bool fn_02379c08(void* p) { return false; }

extern "C" bool fn_02379c10(void* p) { return true; }

extern "C" void* fn_02379c1c(void*, void*) { return 0; }

extern "C" int fn_02379c24(const void*) { return 0; }

extern "C" bool fn_02379c2c(void* p) { return true; }

extern "C" void* fn_02379c34(const void*) { return 0; }

extern "C" bool fn_02379c3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02379c50(void*) {}

extern "C" void* fn_02379c54(const void*, unsigned int) { return 0; }

extern "C" bool fn_02379f7c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a254, data_1048a250, data_100930e8, Token,
                            data_10485ed4, data_10486d3c, data_100930d8, Token, data_10485ed0,
                            data_10486d38, data_100930c8);

extern "C" bool fn_02379f84(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
