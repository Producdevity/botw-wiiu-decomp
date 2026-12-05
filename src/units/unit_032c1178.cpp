#include "botw/virtual_callback_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_032c0740(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c074c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c0758(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032c0764(void* p) { return false; }

extern "C" bool fn_032c076c(void* p) { return false; }

extern "C" bool fn_032c0774(void* p) { return true; }

extern "C" bool fn_032c077c(void* p) { return true; }

extern "C" bool fn_032c0784(void* p) { return false; }

extern "C" bool fn_032c078c(void* p) { return false; }

extern "C" bool fn_032c0794(void* p) { return true; }

extern "C" void* fn_032c07a0(void*, void*) { return 0; }

extern "C" int fn_032c07a8(const void*) { return 0; }

extern "C" bool fn_032c07b0(void* p) { return true; }

extern "C" void* fn_032c07b8(const void*) { return 0; }

extern "C" bool fn_032c07c0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032c07d4(void*) {}

extern "C" void* fn_032c07d8(const void*, unsigned int) { return 0; }

extern "C" bool fn_032c07e0(void*, const void*) { return true; }

extern "C" bool fn_032c0934(void* p) { return true; }

extern "C" bool fn_032c11cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_032c1210(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032c121c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032c1228(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032c1234(void* p) { return false; }

extern "C" bool fn_032c123c(void* p) { return false; }

extern "C" bool fn_032c1244(void* p) { return true; }

extern "C" bool fn_032c124c(void* p) { return false; }

extern "C" bool fn_032c1254(void* p) { return false; }

extern "C" bool fn_032c125c(void* p) { return true; }

extern "C" void* fn_032c1268(void*, void*) { return 0; }

extern "C" int fn_032c1270(const void*) { return 0; }

extern "C" bool fn_032c1278(void* p) { return true; }

extern "C" void* fn_032c1280(const void*) { return 0; }

extern "C" bool fn_032c1288(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032c129c(void*) {}

extern "C" void* fn_032c12a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_032c1438(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fcf4, data_10492cd0, data_102a71f0, Token,
                            data_10485ed4, data_10486d3c, data_102a71e0, Token, data_10485ed0,
                            data_10486d38, data_102a71d0);

extern "C" bool fn_032c1440(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
