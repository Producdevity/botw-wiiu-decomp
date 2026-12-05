#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0208c118(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0208c16c(void* p) { return true; }

extern "C" bool fn_0208d5f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_0208d63c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0208d680(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0208d68c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0208d698(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0208d6a4(void* p) { return false; }

extern "C" bool fn_0208d6ac(void* p) { return false; }

extern "C" bool fn_0208d6b4(void* p) { return true; }

extern "C" bool fn_0208d6bc(void* p) { return false; }

extern "C" bool fn_0208d6c4(void* p) { return false; }

extern "C" bool fn_0208d6cc(void* p) { return true; }

extern "C" void* fn_0208d6d8(void*, void*) { return 0; }

extern "C" int fn_0208d6e0(const void*) { return 0; }

extern "C" bool fn_0208d6e8(void* p) { return true; }

extern "C" void* fn_0208d6f0(const void*) { return 0; }

extern "C" bool fn_0208d6f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0208d70c(void*) {}

extern "C" void* fn_0208d710(const void*, unsigned int) { return 0; }

extern "C" bool fn_0208dbe8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487128, data_10487124, data_10011138, Token,
                            data_10485ed4, data_10486d3c, data_10011128, Token, data_10485ed0,
                            data_10486d38, data_10011118);

extern "C" bool fn_0208dbf0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_0208dcac(void* p) { return true; }

extern "C" const float data_10011114;

extern "C" const float data_10011174;

extern "C" float fn_0208dcb4(float x) {
    return data_10011114 + ((x - data_10011114) * (x - data_10011114) + data_10011174);
}
