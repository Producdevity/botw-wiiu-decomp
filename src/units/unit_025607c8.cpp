#include "botw/runtime_type_chain.h"

extern "C" unsigned data_104d0cb8;

extern "C" float data_104d0cbc;

extern "C" float data_104d0cc0;

extern "C" unsigned data_104d0cc4;

extern "C" const float data_100dfb08;

extern "C" const float data_100dfb0c;

extern "C" void fn_025607c8() {
    data_104d0cb8 = 0;
    data_104d0cbc = data_100dfb08;
    data_104d0cc0 = data_100dfb0c;
    data_104d0cc4 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b9a0, data_1048b9a4, data_100dfa38, Token,
                            data_10485ed8, data_10486e88, data_100dfa28, Token, data_10485ed0,
                            data_10486d38, data_100dfa18);

extern "C" bool fn_02560808(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
