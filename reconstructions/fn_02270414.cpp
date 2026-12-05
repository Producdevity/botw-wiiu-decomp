#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104892b0, data_104892b4, data_100686f0,
                            Pointer, data_10489298, data_10489294, data_100686e0,
                            Pointer, data_10487958, data_10487954, data_100686d0,
                            Token, data_10485ed4, data_10486d3c, data_100686c0,
                            Token, data_10485ed0, data_10486d38, data_100686b0);

extern "C" bool fn_02270414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
