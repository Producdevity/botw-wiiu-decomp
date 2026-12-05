#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487440, data_1049739c, data_103461b4,
                            Pointer, data_10487408, data_10497368, data_103461a4,
                            Pointer, data_10487404, data_1049667c, data_10346194,
                            Token, data_104873f8, data_10495dd4, data_10346184,
                            Token, data_10486300, data_10495dac, data_10346174);

extern "C" bool fn_0396acc8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
