#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10492258, data_10495b30, data_102f30ec,
                            Pointer, data_10486700, data_10486f80, data_102f30dc,
                            Pointer, data_104866fc, data_10486f7c, data_102f30cc,
                            Pointer, data_104866f8, data_10486f78, data_102f308c);

extern "C" bool fn_035eda80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
