#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_020bcbb8(char** self) {
    *(unsigned short*)(*self + 1190) |= 2;
    return 1;
}

extern "C" unsigned data_1049d378;

extern "C" float data_1049d37c;

extern "C" float data_1049d380;

extern "C" unsigned data_1049d384;

extern "C" const float data_10016014;

extern "C" const float data_10016018;

extern "C" void fn_020bd2b8() {
    data_1049d378 = 0;
    data_1049d37c = data_10016014;
    data_1049d380 = data_10016018;
    data_1049d384 = 0x8004efu;
}

extern "C" bool fn_020bd2f8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020bd304(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020bd310(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020bd31c(void* p) { return false; }

extern "C" bool fn_020bd324(void* p) { return false; }

extern "C" bool fn_020bd32c(void* p) { return true; }

extern "C" bool fn_020bd334(void* p) { return false; }

extern "C" bool fn_020bd33c(void* p) { return false; }

extern "C" bool fn_020bd344(void* p) { return true; }

extern "C" void* fn_020bd350(void*, void*) { return 0; }

extern "C" int fn_020bd358(const void*) { return 0; }

extern "C" bool fn_020bd360(void* p) { return true; }

extern "C" void* fn_020bd368(const void*) { return 0; }

extern "C" bool fn_020bd370(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020bd384(void*) {}

extern "C" void* fn_020bd388(const void*, unsigned int) { return 0; }

extern "C" bool fn_020bd390(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487310, data_1048730c, data_10015f70, Token,
                            data_10485ed4, data_10486d3c, data_10015f50, Token, data_10485ed0,
                            data_10486d38, data_10015f40);

extern "C" bool fn_020bd398(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
