#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048794c, data_10487950, data_100241b4,
                            Pointer, data_10487160, data_1048715c, data_100241a4,
                            Pointer, data_10487130, data_10487158, data_10024194,
                            Token, data_10485ed4, data_10486d3c, data_10024184,
                            Token, data_10485ed0, data_10486d38, data_10024174);

extern "C" bool fn_0211067c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
