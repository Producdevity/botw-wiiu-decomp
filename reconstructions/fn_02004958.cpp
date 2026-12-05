#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104864c0, data_104864c4, data_10001870,
                            Pointer, data_104864b4, data_104864b8, data_10001860,
                            Pointer, data_1048643c, data_104864b0, data_10001850,
                            Token, data_1048624c, data_104864ac, data_10001830,
                            Token, data_1048623c, data_104864a8, data_10001810);

extern "C" bool fn_02004958(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
