#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487444, data_10497398, data_10346004,
                            Pointer, data_10487410, data_10497360, data_10345ff4,
                            Pointer, data_10487404, data_1049667c, data_10345fe4,
                            Token, data_104873f8, data_10495dd4, data_10345fd4,
                            Token, data_10486300, data_10495dac, data_10345fc4);

extern "C" bool fn_0396aa48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
