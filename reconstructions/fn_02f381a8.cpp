#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104866b4, data_10491fc4, data_1022a524,
                            Pointer, data_10485f08, data_1048b0d8, data_1022a514,
                            Pointer, data_10485eec, data_104868ec, data_1022a504,
                            Pointer, data_10485ee8, data_10486a8c, data_1022a4f4);

extern "C" bool fn_02f381a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
