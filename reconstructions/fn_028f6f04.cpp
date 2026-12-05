#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048dc50, data_1048dc54, data_1015de00,
                            Pointer, data_1048c02c, data_1048c030, data_1015ddf0,
                            Pointer, data_1048b1d4, data_1048b1d8, data_1015dde0,
                            Token, data_10485ed8, data_10486e88, data_1015ddd0,
                            Token, data_10485ed0, data_10486d38, data_1015ddc0);

extern "C" bool fn_028f6f04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
