#include "botw/runtime_type_chain.h"

extern "C" unsigned data_1049997c;

extern "C" float data_10499980;

extern "C" float data_10499984;

extern "C" unsigned data_10499988;

extern "C" const float data_100049d8;

extern "C" const float data_100049dc;

extern "C" void fn_02023470() {
    data_1049997c = 0;
    data_10499980 = data_100049d8;
    data_10499984 = data_100049dc;
    data_10499988 = 0x8004efu;
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104867b4, data_104868e0, data_100049b4, Token,
                            data_104867b0, data_104868dc, data_100049a4, Token, data_104867ac,
                            data_104868d8, data_10004994);

extern "C" bool fn_020234b0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
