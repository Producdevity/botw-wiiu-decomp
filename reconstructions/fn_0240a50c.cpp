#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aa48, data_1048aa4c, data_100abf70,
                            Pointer, data_104879ac, data_104879a8, data_100abf60,
                            Pointer, data_10485ed4, data_10486d3c, data_100abf50,
                            Pointer, data_10485ed0, data_10486d38, data_100abf40);

extern "C" bool fn_0240a50c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
