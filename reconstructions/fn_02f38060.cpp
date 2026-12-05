#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104866b0, data_10491fe0, data_1022a544,
                            Pointer, data_104866a8, data_10491fdc, data_1022a524,
                            Pointer, data_10485f08, data_1048b0d8, data_1022a514,
                            Token, data_10485eec, data_104868ec, data_1022a504,
                            Token, data_10485ee8, data_10486a8c, data_1022a4f4);

extern "C" bool fn_02f38060(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
