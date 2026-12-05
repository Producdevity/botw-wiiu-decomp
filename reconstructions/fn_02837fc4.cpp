#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d4d8, data_1048d4dc, data_10141ee8,
                            Pointer, data_1048d4c4, data_1048d4c8, data_10141ed8,
                            Pointer, data_10486fb0, data_1048d4a0, data_10141ec8,
                            Token, data_10485ed8, data_10486e88, data_10141eb8,
                            Token, data_10485ed0, data_10486d38, data_10141ea8);

extern "C" bool fn_02837fc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
