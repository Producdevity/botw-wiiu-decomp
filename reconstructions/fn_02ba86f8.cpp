#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_1048fc10, data_10490574, data_101b4ecc,
                            Token, data_1048fc08, data_1049056c, data_101b4ebc,
                            Token, data_1048fc04, data_10490568, data_101b4eac,
                            Token, data_1048fbfc, data_1049055c, data_101b4e9c,
                            Token, data_1048fbf8, data_10490558, data_101b4e8c,
                            Token, data_1048fbdc, data_10490534, data_101b4e7c,
                            Pointer, data_10485ed4, data_10486d3c, data_101b4e6c,
                            Token, data_10485ed0, data_10486d38, data_101b4df4);

extern "C" bool fn_02ba86f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
