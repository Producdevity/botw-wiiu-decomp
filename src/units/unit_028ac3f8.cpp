#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_028abec8(void* p) { return 8; }

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_028abf68(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_028abfbc(void* p) { return true; }

extern "C" bool fn_028ac620(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_028ac664(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_028ac670(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_028ac67c(void* p) { return false; }

extern "C" bool fn_028ac684(void* p) { return false; }

extern "C" bool fn_028ac68c(void* p) { return true; }

extern "C" bool fn_028ac694(void* p) { return false; }

extern "C" bool fn_028ac69c(void* p) { return false; }

extern "C" bool fn_028ac6a4(void* p) { return true; }

extern "C" int fn_028ac84c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_028ac854(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_028ac874(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_028ac87c(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048dad0, data_1048dad4, data_10154ea8, Token,
                            data_10485ed8, data_10486e88, data_10154e98, Token, data_10485ed0,
                            data_10486d38, data_10154e88);

extern "C" bool fn_028ac888(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
