#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104928e4, data_104928e8, data_10296b28,
                            Pointer, data_10485f00, data_10491374, data_10296a28,
                            Pointer, data_10485ef8, data_10491370, data_10296848,
                            Pointer, data_10485ef4, data_10491324, data_10296768);

extern "C" bool fn_0320608c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
