#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d670, data_1048d674, data_10145db8,
                            Pointer, data_1048b250, data_1048b24c, data_10145da8,
                            Pointer, data_1048b248, data_1048b244, data_10145d98,
                            Token, data_10485ed8, data_10486e88, data_10145d88,
                            Token, data_10485ed0, data_10486d38, data_10145d78);

extern "C" bool fn_0284f478(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
