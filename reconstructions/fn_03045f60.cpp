#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486754, data_10492180, data_10259948,
                            Pointer, data_10486448, data_1048b62c, data_10259938,
                            Pointer, data_10486418, data_1048b628, data_10259928,
                            Token, data_10486218, data_1048b624, data_10259918,
                            Token, data_10486204, data_1048b620, data_10259908);

extern "C" bool fn_03045f60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
