#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048ad88, data_1048ad84, data_100b541c,
                            Pointer, data_10489210, data_1048920c, data_100b540c,
                            Pointer, data_10487130, data_10487158, data_100b53fc,
                            Token, data_10485ed4, data_10486d3c, data_100b53ec,
                            Token, data_10485ed0, data_10486d38, data_100b53dc);

extern "C" bool fn_0243bdec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
