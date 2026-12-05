#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c60c, data_1048c610, data_10110ef0,
                            Pointer, data_1048c5fc, data_1048c600, data_10110ee0,
                            Pointer, data_10485ed8, data_10486e88, data_10110ed0,
                            Pointer, data_10485ed0, data_10486d38, data_10110ec0);

extern "C" bool fn_026c2f64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
