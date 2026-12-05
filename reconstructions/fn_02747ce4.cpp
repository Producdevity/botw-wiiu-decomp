#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cb14, data_1048cb18, data_10122c10,
                            Pointer, data_1048b498, data_1048b49c, data_10122c00,
                            Pointer, data_1048b490, data_1048b494, data_10122bd0,
                            Token, data_10485ed8, data_10486e88, data_10122bc0,
                            Token, data_10485ed0, data_10486d38, data_10122bb0);

extern "C" bool fn_02747ce4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
