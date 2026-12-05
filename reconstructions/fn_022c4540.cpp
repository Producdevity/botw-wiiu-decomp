#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489820, data_1048981c, data_100750dc,
                            Pointer, data_10487520, data_10487524, data_100750cc,
                            Pointer, data_10487130, data_10487158, data_100750bc,
                            Token, data_10485ed4, data_10486d3c, data_100750ac,
                            Token, data_10485ed0, data_10486d38, data_1007509c);

extern "C" bool fn_022c4540(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
