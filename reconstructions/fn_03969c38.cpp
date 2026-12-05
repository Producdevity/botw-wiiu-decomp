#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048742c, data_10497390, data_10345a64,
                            Pointer, data_10487408, data_10497368, data_10345a54,
                            Pointer, data_10487404, data_1049667c, data_10345a44,
                            Token, data_104873f8, data_10495dd4, data_10345a34,
                            Token, data_10486300, data_10495dac, data_10345a24);

extern "C" bool fn_03969c38(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
