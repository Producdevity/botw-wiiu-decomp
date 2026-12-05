#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489b50, data_10489b54, data_1007e330,
                            Pointer, data_10487160, data_1048715c, data_1007e320,
                            Pointer, data_10487130, data_10487158, data_1007e310,
                            Token, data_10485ed4, data_10486d3c, data_1007e300,
                            Token, data_10485ed0, data_10486d38, data_1007e2f0);

extern "C" bool fn_02301030(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
