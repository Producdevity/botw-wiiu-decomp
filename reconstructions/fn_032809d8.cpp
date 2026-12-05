#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbcc, data_1049297c, data_1029f060,
                            Pointer, data_10486d78, data_10486e2c, data_1029f050,
                            Pointer, data_10485ed4, data_10486d3c, data_1029f040,
                            Pointer, data_10485ed0, data_10486d38, data_1029f030);

extern "C" bool fn_032809d8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
