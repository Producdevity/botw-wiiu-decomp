#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048937c, data_10489380, data_1006a3ac,
                            Pointer, data_10487388, data_10487384, data_1006a39c,
                            Pointer, data_10487130, data_10487158, data_1006a38c,
                            Token, data_10485ed4, data_10486d3c, data_1006a37c,
                            Token, data_10485ed0, data_10486d38, data_1006a36c);

extern "C" bool fn_02279654(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
