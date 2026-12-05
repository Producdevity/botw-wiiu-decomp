#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10491fe4, data_10491fe8, data_1022a7f4,
                            Pointer, data_10485f08, data_1048b0d8, data_1022a7e4,
                            Pointer, data_10485eec, data_104868ec, data_1022a7d4,
                            Pointer, data_10485ee8, data_10486a8c, data_1022a7c4);

extern "C" bool fn_02f386c4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
