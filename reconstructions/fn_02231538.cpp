#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10488ed0, data_10488ecc, data_1005ce1c,
                            Pointer, data_104882a8, data_104882a4, data_1005ce0c,
                            Pointer, data_104882a0, data_1048829c, data_1005cdfc,
                            Token, data_10485ed4, data_10486d3c, data_1005cdec,
                            Token, data_10485ed0, data_10486d38, data_1005cddc);

extern "C" bool fn_02231538(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
