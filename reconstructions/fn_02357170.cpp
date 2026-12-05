#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a06c, data_1048a070, data_1008d644,
                            Token, data_10485ed4, data_10486d3c, data_1008d634,
                            Token, data_10485ed0, data_10486d38, data_1008d624);

extern "C" bool fn_02357170(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
