#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489bf0, data_10489bf4, data_10080138,
                            Pointer, data_10489128, data_1048912c, data_10080128,
                            Pointer, data_10487130, data_10487158, data_10080118,
                            Token, data_10485ed4, data_10486d3c, data_10080108,
                            Token, data_10485ed0, data_10486d38, data_100800f8);

extern "C" bool fn_02308050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
