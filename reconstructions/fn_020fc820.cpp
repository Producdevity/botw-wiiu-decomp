#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048780c, data_10487810, data_10020394,
                            Pointer, data_10487130, data_10487158, data_1002035c,
                            Pointer, data_10485ed4, data_10486d3c, data_1002034c,
                            Pointer, data_10485ed0, data_10486d38, data_1002033c);

extern "C" bool fn_020fc820(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
