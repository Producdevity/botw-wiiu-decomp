#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_022ff974(void* p) { return *(float*)(*(char**)((char*)p + 36) + 0); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022ffa0c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022ffa60(void* p) { return true; }

extern "C" void fn_022ffba8() {}

extern "C" bool fn_022fff1c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022fff60(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022fff6c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022fff78(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022fff84(void* p) { return false; }

extern "C" bool fn_022fff8c(void* p) { return false; }

extern "C" bool fn_022fff94(void* p) { return true; }

extern "C" bool fn_022fff9c(void* p) { return false; }

extern "C" bool fn_022fffa4(void* p) { return false; }

extern "C" bool fn_022fffac(void* p) { return true; }

extern "C" void* fn_022fffb8(void*, void*) { return 0; }

extern "C" int fn_022fffc0(const void*) { return 0; }

extern "C" bool fn_022fffc8(void* p) { return true; }

extern "C" void* fn_022fffd0(const void*) { return 0; }

extern "C" bool fn_022fffd8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022fffec(void*) {}

extern "C" void* fn_022ffff0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02300188(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104870a8, data_104870a4, data_1007de10, Token,
                            data_10485ed4, data_10486d3c, data_1007de00, Token, data_10485ed0,
                            data_10486d38, data_1007ddf0);

extern "C" bool fn_02300190(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
