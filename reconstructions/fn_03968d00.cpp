#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048741c, data_10497384, data_10345414,
                            Pointer, data_10487410, data_10497360, data_10345404,
                            Pointer, data_10487404, data_1049667c, data_103453f4,
                            Token, data_104873f8, data_10495dd4, data_103453e4,
                            Token, data_10486300, data_10495dac, data_103453d4);

extern "C" bool fn_03968d00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
