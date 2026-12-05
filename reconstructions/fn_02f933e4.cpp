#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104916d0, data_104916cc, data_10237e6c,
                            Pointer, data_10486708, data_10486fec, data_10237e2c,
                            Pointer, data_10486700, data_10486f80, data_10237e1c,
                            Token, data_104866fc, data_10486f7c, data_10237e0c,
                            Token, data_104866f8, data_10486f78, data_10237cfc);

extern "C" bool fn_02f933e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
