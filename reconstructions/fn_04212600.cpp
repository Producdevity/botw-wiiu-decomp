#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104863d8, data_10498a8c, data_10418020,
                            Token, data_104863d4, data_10491348, data_10418010,
                            Token, data_104863cc, data_1049134c, data_10418000);

extern "C" bool fn_04212600(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
