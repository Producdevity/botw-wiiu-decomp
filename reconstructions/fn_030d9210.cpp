#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104863f4, data_10491344, data_1027c880,
                            Token, data_104863d4, data_10491348, data_1027c870,
                            Token, data_104863cc, data_1049134c, data_1027c860);

extern "C" bool fn_030d9210(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
