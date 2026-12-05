#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char fn_022d87b8(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 40) + 0);
}

extern "C" float fn_022d87c4(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022d8930(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022d8b48(void* p) { return true; }

extern "C" bool fn_022d9c8c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022d9cd0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022d9d14(void* p) { return (*(unsigned char*)((char*)p + 11) >> 2) & 1; }

extern "C" bool fn_022d9d20(void* p) { return false; }

extern "C" bool fn_022d9d28(void* p) { return false; }

extern "C" bool fn_022d9d30(void* p) { return true; }

extern "C" bool fn_022d9d38(void* p) { return false; }

extern "C" bool fn_022d9d40(void* p) { return false; }

extern "C" bool fn_022d9d48(void* p) { return true; }

extern "C" void* fn_022d9d54(void*, void*) { return 0; }

extern "C" int fn_022d9d5c(const void*) { return 0; }

extern "C" bool fn_022d9d64(void* p) { return true; }

extern "C" void* fn_022d9d6c(const void*) { return 0; }

extern "C" bool fn_022d9d74(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022d9d88(void*) {}

extern "C" void* fn_022d9d8c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022da0b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104898f8, data_104898f4, data_10077ddc, Token,
                            data_10485ed4, data_10486d3c, data_10077dcc, Token, data_10485ed0,
                            data_10486d38, data_10077dbc);

extern "C" bool fn_022da0bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
