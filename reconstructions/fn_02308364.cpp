#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489c18, data_10489c1c, data_100803d4,
                            Pointer, data_10489128, data_1048912c, data_100803c4,
                            Pointer, data_10487130, data_10487158, data_100803b4,
                            Token, data_10485ed4, data_10486d3c, data_100803a4,
                            Token, data_10485ed0, data_10486d38, data_10080394);

extern "C" bool fn_02308364(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
