#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104917f4, data_104917f8, data_102333ec,
                            Pointer, data_10486708, data_10486fec, data_102333dc,
                            Pointer, data_10486700, data_10486f80, data_102333cc,
                            Token, data_104866fc, data_10486f7c, data_102333bc,
                            Token, data_104866f8, data_10486f78, data_10233244);

extern "C" bool fn_02f840ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
