#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022d2da8(void* p) { return true; }

extern "C" int fn_022d2fcc() { return 1; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022d8288(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" bool fn_022d82b4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022d82f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_022d833c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022d8348(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022d8354(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022d8360(void* p) { return false; }

extern "C" bool fn_022d8368(void* p) { return false; }

extern "C" bool fn_022d8370(void* p) { return true; }

extern "C" bool fn_022d8378(void* p) { return false; }

extern "C" bool fn_022d8380(void* p) { return false; }

extern "C" bool fn_022d8388(void* p) { return true; }

extern "C" void* fn_022d8394(void*, void*) { return 0; }

extern "C" int fn_022d839c(const void*) { return 0; }

extern "C" bool fn_022d83a4(void* p) { return true; }

extern "C" void* fn_022d83ac(const void*) { return 0; }

extern "C" bool fn_022d83b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022d83c8(void*) {}

extern "C" void* fn_022d83cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022d86f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104898f0, data_104898ec, data_10077ab0, Token,
                            data_10485ed4, data_10486d3c, data_10077aa0, Token, data_10485ed0,
                            data_10486d38, data_10077a90);

extern "C" bool fn_022d86fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
