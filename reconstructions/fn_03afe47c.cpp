#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_10486728, data_10493a74, data_1036ee70,
                                    Pointer, data_1048677c, data_10493adc, data_1036ee90,
                                    Pointer, data_10486774, data_10493ad4, data_1036ede8);

extern "C" bool fn_03afe47c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
