#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c794, data_1048c798, data_10116b5c,
                            Pointer, data_1048b854, data_1048b850, data_10116b4c,
                            Pointer, data_10485ed8, data_10486e88, data_10116b3c,
                            Pointer, data_10485ed0, data_10486d38, data_10116b2c);

extern "C" bool fn_026e4ed4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
