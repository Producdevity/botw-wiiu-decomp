#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbc4, data_104928fc, data_1029952c,
                            Pointer, data_1048fbc0, data_104928f8, data_1029951c,
                            Pointer, data_10485ed4, data_10486d3c, data_1029950c,
                            Pointer, data_10485ed0, data_10486d38, data_102994fc);

extern "C" bool fn_0325f21c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
