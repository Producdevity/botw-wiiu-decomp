#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487408, data_10497368, data_103458b0,
                            Pointer, data_10487404, data_1049667c, data_103458a0,
                            Pointer, data_104873f8, data_10495dd4, data_10345890,
                            Pointer, data_10486300, data_10495dac, data_10345880);

extern "C" bool fn_039699fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
