#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b3a8, data_1048b3ac, data_100cc874,
                            Pointer, data_1048b1b4, data_1048b1b8, data_100cc864,
                            Pointer, data_10485ed8, data_10486e88, data_100cc854,
                            Pointer, data_10485ed0, data_10486d38, data_100cc844);

extern "C" bool fn_024e5628(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
