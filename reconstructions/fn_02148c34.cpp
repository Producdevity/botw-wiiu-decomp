#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487cf8, data_10487cfc, data_1002d17c,
                            Pointer, data_10486d78, data_10486e2c, data_1002d16c,
                            Pointer, data_10485ed4, data_10486d3c, data_1002d15c,
                            Pointer, data_10485ed0, data_10486d38, data_1002d14c);

extern "C" bool fn_02148c34(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
