#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488dfc, data_10488e00, data_1005a198,
                            Pointer, data_10487388, data_10487384, data_1005a188,
                            Pointer, data_10487130, data_10487158, data_1005a178,
                            Token, data_10485ed4, data_10486d3c, data_1005a168,
                            Token, data_10485ed0, data_10486d38, data_1005a158);

extern "C" bool fn_02223808(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
