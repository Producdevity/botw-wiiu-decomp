#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cfe4, data_1048cfe8, data_101aa3ec,
                            Pointer, data_10486330, data_10486334, data_101aa3dc,
                            Pointer, data_10485ce0, data_10485ce4, data_101aa3bc,
                            Token, data_10485cd8, data_10485cdc, data_101aa3ac,
                            Token, data_10485cd0, data_10485cd4, data_101aa39c);

extern "C" bool fn_02b08268(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
