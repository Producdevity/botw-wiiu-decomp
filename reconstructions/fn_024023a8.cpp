#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487744, data_10487748, data_100aa880,
                            Pointer, data_10487388, data_10487384, data_100aa870,
                            Pointer, data_10487130, data_10487158, data_100aa860,
                            Token, data_10485ed4, data_10486d3c, data_100aa850,
                            Token, data_10485ed0, data_10486d38, data_100aa840);

extern "C" bool fn_024023a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
