#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048f538, data_1048f534, data_1022ce48,
                            Pointer, data_10486708, data_10486fec, data_1022ce28,
                            Pointer, data_10486700, data_10486f80, data_1022ce18,
                            Token, data_104866fc, data_10486f7c, data_1022ce08,
                            Token, data_104866f8, data_10486f78, data_1022cc80);

extern "C" bool fn_02f4c1dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
