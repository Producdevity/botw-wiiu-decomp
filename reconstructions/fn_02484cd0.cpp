#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b0bc, data_1048b0c0, data_100c1ab0,
                            Pointer, data_1048643c, data_104864b0, data_100c1aa0,
                            Pointer, data_1048624c, data_104864ac, data_100c1a80,
                            Pointer, data_1048623c, data_104864a8, data_100c1a60);

extern "C" bool fn_02484cd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
