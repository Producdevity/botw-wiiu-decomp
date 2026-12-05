#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dc4c, data_1048dc48, data_1015dbf4,
                            Pointer, data_1048c218, data_1048c21c, data_1015dbe4,
                            Pointer, data_10485ed8, data_10486e88, data_1015dbd4,
                            Pointer, data_10485ed0, data_10486d38, data_1015dbc4);

extern "C" bool fn_028f6860(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
