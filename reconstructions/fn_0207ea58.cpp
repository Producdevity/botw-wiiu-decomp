#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486fcc, data_10486fd0, data_1000e7fc,
                            Pointer, data_10486f44, data_10486f48, data_1000e7ec,
                            Pointer, data_10486f38, data_10486f3c, data_1000e7dc,
                            Token, data_10485ed4, data_10486d3c, data_1000e7cc,
                            Token, data_10485ed0, data_10486d38, data_1000e7bc);

extern "C" bool fn_0207ea58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
