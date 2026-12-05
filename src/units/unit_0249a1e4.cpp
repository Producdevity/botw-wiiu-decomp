#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104cac10;

extern "C" float data_104cac14;

extern "C" float data_104cac18;

extern "C" unsigned data_104cac1c;

extern "C" const float data_100c3e78;

extern "C" const float data_100c3e7c;

extern "C" void fn_0249a1e4() {
    data_104cac10 = 0;
    data_104cac14 = data_100c3e78;
    data_104cac18 = data_100c3e7c;
    data_104cac1c = 0x8004efu;
}

extern "C" bool fn_0249a224(void* p) { return true; }

extern "C" bool fn_0249a260(void* p) { return false; }

extern "C" const float data_100c3e80;

extern "C" float fn_0249a2a4(void* p) { return data_100c3e80; }

extern "C" bool fn_0249a2b0(void* p) { return false; }

extern "C" bool fn_0249a2b8(void* p) { return false; }

extern "C" bool fn_0249a2c8(void* p) { return false; }

extern "C" bool fn_0249a2d0(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048b0f4, data_1048b0f8, data_100c3e68, Pointer,
                            data_1048b0ec, data_1048b0f0, data_100c3e58, Pointer, data_104870d8,
                            data_1048b0dc, data_100c3e48, Token, data_10485cd8, data_10485cdc,
                            data_100c3e38, Token, data_10485cd0, data_10485cd4, data_100c3e28);

extern "C" bool fn_0249a44c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
