#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b5b8, data_1048b5bc, data_100d3578,
                            Pointer, data_1048b15c, data_1048b160, data_100d3568,
                            Pointer, data_1048b154, data_1048b158, data_100d3558,
                            Token, data_10485ed8, data_10486e88, data_100d3548,
                            Token, data_10485ed0, data_10486d38, data_100d3538);

extern "C" bool fn_0250d63c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
