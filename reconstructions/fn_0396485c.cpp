#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487450, data_10497344, data_10343bcc,
                            Pointer, data_10487448, data_10496658, data_10343bbc,
                            Pointer, data_104873f8, data_10495dd4, data_10343bac,
                            Pointer, data_10486300, data_10495dac, data_10343b9c);

extern "C" bool fn_0396485c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
