#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023611d4(void* p) { return true; }

extern "C" bool fn_023617ec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02361830(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0236183c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02361848(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02361854(void* p) { return false; }

extern "C" bool fn_0236185c(void* p) { return false; }

extern "C" bool fn_02361864(void* p) { return true; }

extern "C" bool fn_0236186c(void* p) { return false; }

extern "C" bool fn_02361874(void* p) { return false; }

extern "C" bool fn_0236187c(void* p) { return true; }

extern "C" void* fn_02361888(void*, void*) { return 0; }

extern "C" int fn_02361890(const void*) { return 0; }

extern "C" bool fn_02361898(void* p) { return true; }

extern "C" void* fn_023618a0(const void*) { return 0; }

extern "C" bool fn_023618a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023618bc(void*) {}

extern "C" void* fn_023618c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02361a58(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a100, data_1048a0fc, data_1008f4dc, Token,
                            data_10485ed4, data_10486d3c, data_1008f4a4, Token, data_10485ed0,
                            data_10486d38, data_1008f494);

extern "C" bool fn_02361a60(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
