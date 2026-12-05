#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02400100(void* p) { return true; }

extern "C" unsigned data_104c4cb8;

extern "C" float data_104c4cbc;

extern "C" float data_104c4cc0;

extern "C" unsigned data_104c4cc4;

extern "C" const float data_100aa3c4;

extern "C" const float data_100aa3c8;

extern "C" void fn_024006e8() {
    data_104c4cb8 = 0;
    data_104c4cbc = data_100aa3c4;
    data_104c4cc0 = data_100aa3c8;
    data_104c4cc4 = 0x8004efu;
}

extern "C" bool fn_02400728(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0240076c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_024007b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024007bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024007c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024007d4(void* p) { return false; }

extern "C" bool fn_024007dc(void* p) { return false; }

extern "C" bool fn_024007e4(void* p) { return true; }

extern "C" bool fn_024007ec(void* p) { return false; }

extern "C" bool fn_024007f4(void* p) { return false; }

extern "C" bool fn_024007fc(void* p) { return true; }

extern "C" bool fn_02400808(void* p) { return false; }

extern "C" bool fn_02400810(void* p) { return false; }

extern "C" bool fn_02400818(void* p) { return true; }

extern "C" bool fn_02400820(void* p) { return false; }

extern "C" bool fn_02400840(void* p) { return false; }

extern "C" bool fn_02400b68(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a9a0, data_1048a9a4, data_100aa348, Token,
                            data_10485ed4, data_10486d3c, data_100aa338, Token, data_10485ed0,
                            data_10486d38, data_100aa328);

extern "C" bool fn_02400b70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
