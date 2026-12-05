#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048870c, data_10488710, data_1004910c,
                            Pointer, data_104886fc, data_10488700, data_100490fc,
                            Pointer, data_10485ed4, data_10486d3c, data_100490ec,
                            Pointer, data_10485ed0, data_10486d38, data_100490dc);

extern "C" bool fn_021dc6ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
