#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104893e8, data_104893ec, data_1006b048,
                            Pointer, data_10487388, data_10487384, data_1006b038,
                            Pointer, data_10487130, data_10487158, data_1006b028,
                            Token, data_10485ed4, data_10486d3c, data_1006b018,
                            Token, data_10485ed0, data_10486d38, data_1006b008);

extern "C" bool fn_0227c018(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
