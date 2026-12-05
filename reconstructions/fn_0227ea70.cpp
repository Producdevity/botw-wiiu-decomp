#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_10489418, data_1048941c, data_1006b8f8,
                            Token, data_10488284, data_10488288, data_1006b888,
                            Token, data_10487af8, data_10487afc, data_1006b878,
                            Token, data_104876f0, data_104876f4, data_1006b868,
                            Token, data_10487388, data_10487384, data_1006b858,
                            Token, data_10487130, data_10487158, data_1006b848,
                            Pointer, data_10485ed4, data_10486d3c, data_1006b838,
                            Token, data_10485ed0, data_10486d38, data_1006b828);

extern "C" bool fn_0227ea70(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
