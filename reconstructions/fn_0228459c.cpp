#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487488, data_1048748c, data_1006c5a8,
                            Pointer, data_10487388, data_10487384, data_1006c598,
                            Pointer, data_10487130, data_10487158, data_1006c588,
                            Token, data_10485ed4, data_10486d3c, data_1006c578,
                            Token, data_10485ed0, data_10486d38, data_1006c568);

extern "C" bool fn_0228459c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
