#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d34c, data_1048d348, data_1013dbc8,
                            Pointer, data_1048d334, data_1048d330, data_1013dbb8,
                            Pointer, data_10485ed8, data_10486e88, data_1013dba8,
                            Pointer, data_10485ed0, data_10486d38, data_1013db98);

extern "C" bool fn_0281a9e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
