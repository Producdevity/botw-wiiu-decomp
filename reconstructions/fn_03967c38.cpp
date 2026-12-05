#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048740c, data_1049737c, data_10345040,
                            Pointer, data_10487408, data_10497368, data_10345030,
                            Pointer, data_10487404, data_1049667c, data_10345020,
                            Token, data_104873f8, data_10495dd4, data_10345010,
                            Token, data_10486300, data_10495dac, data_10345000);

extern "C" bool fn_03967c38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
