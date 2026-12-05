#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cb5c, data_1048cb60, data_10124118,
                            Pointer, data_104892c8, data_1048b1fc, data_101240a0,
                            Pointer, data_10485ed8, data_10486e88, data_10124090,
                            Pointer, data_10485ed0, data_10486d38, data_10124080);

extern "C" bool fn_0275302c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
