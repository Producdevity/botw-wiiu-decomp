#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048847c, data_10488480, data_10255540,
                            Pointer, data_10486708, data_10486fec, data_10255500,
                            Pointer, data_10486700, data_10486f80, data_102554f0,
                            Token, data_104866fc, data_10486f7c, data_102554e0,
                            Token, data_104866f8, data_10486f78, data_10255300);

extern "C" bool fn_030307f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
