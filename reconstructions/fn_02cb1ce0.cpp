#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ffb4, data_10491054, data_101d43dc,
                            Pointer, data_1048999c, data_104899a0, data_101d43cc,
                            Pointer, data_10487130, data_10487158, data_101d438c,
                            Token, data_10485ed4, data_10486d3c, data_101d437c,
                            Token, data_10485ed0, data_10486d38, data_101d436c);

extern "C" bool fn_02cb1ce0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
