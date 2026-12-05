#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020eba44(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int fn_020eba98() { return 1; }

extern "C" void fn_020ec0a4() {}

extern "C" bool fn_020ecd00(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020ecd44(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020ecd50(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020ecd5c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020ecd68(void* p) { return false; }

extern "C" bool fn_020ecd70(void* p) { return false; }

extern "C" bool fn_020ecd78(void* p) { return true; }

extern "C" bool fn_020ecd80(void* p) { return false; }

extern "C" bool fn_020ecd88(void* p) { return false; }

extern "C" bool fn_020ecd90(void* p) { return true; }

extern "C" void* fn_020ecd9c(void*, void*) { return 0; }

extern "C" int fn_020ecda4(const void*) { return 0; }

extern "C" bool fn_020ecdac(void* p) { return true; }

extern "C" void* fn_020ecdb4(const void*) { return 0; }

extern "C" bool fn_020ecdbc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020ecdd0(void*) {}

extern "C" void* fn_020ecdd4(const void*, unsigned int) { return 0; }

extern "C" bool fn_020ecf6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486f4c, data_10486f50, data_1001d7dc, Token,
                            data_10485ed4, data_10486d3c, data_1001d7cc, Token, data_10485ed0,
                            data_10486d38, data_1001d7bc);

extern "C" bool fn_020ecf74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
