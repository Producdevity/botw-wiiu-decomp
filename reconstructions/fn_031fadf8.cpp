#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048f528, data_10490d18, data_10295e38,
                            Pointer, data_104863b0, data_10490d48, data_10295e28,
                            Pointer, data_10486398, data_10490d44, data_10295e08,
                            Pointer, data_10486394, data_10490d40, data_10295dd8);

extern "C" bool fn_031fadf8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
