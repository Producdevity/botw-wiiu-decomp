#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489b98, data_10489b9c, data_1007ef10,
                            Pointer, data_10489b8c, data_10489b88, data_1007ef00,
                            Pointer, data_10489b84, data_10489b80, data_1007eef0,
                            Token, data_10485ed4, data_10486d3c, data_1007eee0,
                            Token, data_10485ed0, data_10486d38, data_1007eed0);

extern "C" bool fn_02304a2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
