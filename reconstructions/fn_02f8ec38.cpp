#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492050, data_10492054, data_10236dbc,
                            Pointer, data_10486708, data_10486fec, data_10236dac,
                            Pointer, data_10486700, data_10486f80, data_10236d9c,
                            Token, data_104866fc, data_10486f7c, data_10236d8c,
                            Token, data_104866f8, data_10486f78, data_10236d4c);

extern "C" bool fn_02f8ec38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
