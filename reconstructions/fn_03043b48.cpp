#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10490c20, data_104916c0, data_102587ec,
                            Pointer, data_10486708, data_10486fec, data_102587dc,
                            Pointer, data_10486700, data_10486f80, data_102587cc,
                            Token, data_104866fc, data_10486f7c, data_102587bc,
                            Token, data_104866f8, data_10486f78, data_10258714);

extern "C" bool fn_03043b48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
