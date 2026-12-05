#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104882b0, data_104882ac, data_1005cb88,
                            Pointer, data_104882a8, data_104882a4, data_1005cb78,
                            Pointer, data_104882a0, data_1048829c, data_1005cb68,
                            Token, data_10485ed4, data_10486d3c, data_1005cb58,
                            Token, data_10485ed0, data_10486d38, data_1005cb48);

extern "C" bool fn_02230890(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
