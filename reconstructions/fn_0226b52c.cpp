#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489250, data_1048924c, data_1006760c,
                            Pointer, data_10487520, data_10487524, data_100675fc,
                            Pointer, data_10487130, data_10487158, data_100675ec,
                            Token, data_10485ed4, data_10486d3c, data_100675dc,
                            Token, data_10485ed0, data_10486d38, data_100675cc);

extern "C" bool fn_0226b52c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
