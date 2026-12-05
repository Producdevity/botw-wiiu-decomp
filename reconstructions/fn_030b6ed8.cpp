#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104867c8, data_1049160c, data_1027a4b4,
                            Token, data_10485eec, data_104868ec, data_1027a43c,
                            Token, data_10485ee8, data_10486a8c, data_1027a42c);

extern "C" bool fn_030b6ed8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
