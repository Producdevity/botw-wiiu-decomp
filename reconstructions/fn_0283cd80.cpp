#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d528, data_1048d52c, data_10142db0,
                            Pointer, data_1048b1d4, data_1048b1d8, data_10142da0,
                            Pointer, data_10485ed8, data_10486e88, data_10142d90,
                            Pointer, data_10485ed0, data_10486d38, data_10142d80);

extern "C" bool fn_0283cd80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
