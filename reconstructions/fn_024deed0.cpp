#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b30c, data_1048b310, data_100cb4a8,
                            Pointer, data_1048b304, data_1048b308, data_100cb498,
                            Pointer, data_10485ed8, data_10486e88, data_100cb488,
                            Pointer, data_10485ed0, data_10486d38, data_100cb478);

extern "C" bool fn_024deed0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
