#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b510, data_1048b514, data_100d190c,
                            Pointer, data_1048b508, data_1048b50c, data_100d18e4,
                            Pointer, data_104892c8, data_1048b1fc, data_100d1894,
                            Token, data_10485ed8, data_10486e88, data_100d1884,
                            Token, data_10485ed0, data_10486d38, data_100d1874);

extern "C" bool fn_02503ea0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
