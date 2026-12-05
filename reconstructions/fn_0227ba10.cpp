#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104893d0, data_104893d4, data_1006ae10,
                            Pointer, data_104872b4, data_104872b8, data_1006ae00,
                            Pointer, data_10487130, data_10487158, data_1006adf0,
                            Token, data_10485ed4, data_10486d3c, data_1006ade0,
                            Token, data_10485ed0, data_10486d38, data_1006add0);

extern "C" bool fn_0227ba10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
