#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490b3c, data_10490b40, data_10213dd4,
                            Pointer, data_10490b68, data_10490b6c, data_10213dc4,
                            Pointer, data_10490b2c, data_10490b64, data_10213db4,
                            Pointer, data_10489478, data_10490b60, data_10213da4);

extern "C" bool fn_02e37cbc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
