#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bce8, data_1048bcec, data_100eb36c,
                            Pointer, data_1048bce0, data_1048bce4, data_100eb34c,
                            Pointer, data_10485ed8, data_10486e88, data_100eb33c,
                            Pointer, data_10485ed0, data_10486d38, data_100eb32c);

extern "C" bool fn_025aef30(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
