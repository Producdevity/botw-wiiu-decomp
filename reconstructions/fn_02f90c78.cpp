#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048676c, data_10492058, data_10237478,
                            Pointer, data_10486708, data_10486fec, data_10237468,
                            Pointer, data_10486700, data_10486f80, data_10237458,
                            Token, data_104866fc, data_10486f7c, data_10237448,
                            Token, data_104866f8, data_10486f78, data_10237408);

extern "C" bool fn_02f90c78(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
