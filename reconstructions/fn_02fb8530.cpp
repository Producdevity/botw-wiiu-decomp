#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486720, data_104920f4, data_10240f90,
                            Pointer, data_10486708, data_10486fec, data_10240f38,
                            Pointer, data_10486700, data_10486f80, data_10240f28,
                            Token, data_104866fc, data_10486f7c, data_10240f18,
                            Token, data_104866f8, data_10486f78, data_10240d28);

extern "C" bool fn_02fb8530(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
