#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048e374, data_1048e370, data_10175f60,
                            Token, data_10485ed8, data_10486e88, data_10175f50,
                            Token, data_10485ed0, data_10486d38, data_10175f40);

extern "C" bool fn_0299a7ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
