#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_10489318, data_1048931c, data_100691a8,
                            Token, data_10489310, data_10489314, data_10069198,
                            Token, data_10489308, data_1048930c, data_10069188,
                            Token, data_104876f0, data_104876f4, data_10069178,
                            Token, data_10487388, data_10487384, data_10069168,
                            Token, data_10487130, data_10487158, data_10069158,
                            Pointer, data_10485ed4, data_10486d3c, data_10069148,
                            Token, data_10485ed0, data_10486d38, data_10069138);

extern "C" bool fn_02272940(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
