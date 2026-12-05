#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492030, data_10492034, data_10233dfc,
                            Pointer, data_10486708, data_10486fec, data_10233dec,
                            Pointer, data_10486700, data_10486f80, data_10233ddc,
                            Token, data_104866fc, data_10486f7c, data_10233dcc,
                            Token, data_104866f8, data_10486f78, data_10233d8c);

extern "C" bool fn_02f850d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
