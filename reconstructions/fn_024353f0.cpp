#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104899a4, data_104899a8, data_100b436c,
                            Pointer, data_1048999c, data_104899a0, data_100b435c,
                            Pointer, data_10487130, data_10487158, data_100b433c,
                            Token, data_10485ed4, data_10486d3c, data_100b432c,
                            Token, data_10485ed0, data_10486d38, data_100b431c);

extern "C" bool fn_024353f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
