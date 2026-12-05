#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489518, data_1048951c, data_1006d854,
                            Pointer, data_104894e8, data_104894ec, data_1006d844,
                            Pointer, data_104894e0, data_104894e4, data_1006d834,
                            Token, data_10485ed4, data_10486d3c, data_1006d824,
                            Token, data_10485ed0, data_10486d38, data_1006d814);

extern "C" bool fn_02296650(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
