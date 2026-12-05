#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104891ec, data_104891f0, data_10066558,
                            Pointer, data_10487388, data_10487384, data_10066548,
                            Pointer, data_10487130, data_10487158, data_10066538,
                            Token, data_10485ed4, data_10486d3c, data_10066528,
                            Token, data_10485ed0, data_10486d38, data_10066518);

extern "C" bool fn_022672e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
