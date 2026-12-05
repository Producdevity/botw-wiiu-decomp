#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d668, data_1048d66c, data_10145c28,
                            Pointer, data_1048b250, data_1048b24c, data_10145c18,
                            Pointer, data_1048b248, data_1048b244, data_10145c08,
                            Token, data_10485ed8, data_10486e88, data_10145bf8,
                            Token, data_10485ed0, data_10486d38, data_10145be8);

extern "C" bool fn_0284f034(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
