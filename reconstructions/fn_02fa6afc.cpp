#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489d78, data_10489d7c, data_1023daac,
                            Pointer, data_10486708, data_10486fec, data_1023da9c,
                            Pointer, data_10486700, data_10486f80, data_1023da8c,
                            Token, data_104866fc, data_10486f7c, data_1023da7c,
                            Token, data_104866f8, data_10486f78, data_1023d9d4);

extern "C" bool fn_02fa6afc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
