#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022a98a4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022a98f8(void*, void*) { return true; }

extern "C" void fn_022a9b2c(void*) {}

extern "C" bool fn_022a9fc4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_022aa008(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022aa04c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022aa058(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022aa064(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022aa070(void*) { return false; }

extern "C" bool fn_022aa078(void*) { return false; }

extern "C" bool fn_022aa080(void* p) { return true; }

extern "C" bool fn_022aa088(void* p) { return false; }

extern "C" bool fn_022aa090(void* p) { return false; }

extern "C" bool fn_022aa098(void*) { return true; }

extern "C" void fn_022aa0a0(void*) {}

extern "C" void* fn_022aa0a4(void*, void*) { return 0; }

extern "C" int fn_022aa0ac(const void*) { return 0; }

extern "C" bool fn_022aa0b4(void*, void*, void*) { return true; }

extern "C" void* fn_022aa0bc(const void*) { return 0; }

extern "C" bool fn_022aa0c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022aa0d8(void*) {}

extern "C" void* fn_022aa0dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022aa404(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489680, data_10489684, data_10072000, Token,
                            data_10485ed4, data_10486d3c, data_10071ff0, Token, data_10485ed0,
                            data_10486d38, data_10071fe0);

extern "C" bool fn_022aa40c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
