#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"
#include "botw/sentinel_record.h"
#include "botw/vtable_construction.h"

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a5a5c[];

extern "C" void* fn_032b6020(void* storage, const void* arg) {
    return vtable_construction::construct<fn_0379468c, 16, data_102a5a5c>(storage, arg);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032b6084(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032b6104(void*, void*) { return true; }

extern "C" unsigned data_1054d028;

extern "C" float data_1054d02c;

extern "C" float data_1054d030;

extern "C" unsigned data_1054d034;

extern "C" const float data_102a5a54;

extern "C" const float data_102a5a58;

extern "C" void fn_032b6110() {
    sentinel_record::initialize<&data_1054d028, &data_1054d02c, &data_1054d030, &data_1054d034,
                                &data_102a5a54, &data_102a5a58>();
}

extern "C" bool fn_032b6150(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_032b615c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_032b6168(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_032b6174(void*) { return false; }

extern "C" bool fn_032b617c(void*) { return false; }

extern "C" void fn_032b6188(void*) {}

extern "C" bool fn_032b618c(void* p) { return false; }

extern "C" bool fn_032b6194(void* p) { return false; }

extern "C" bool fn_032b619c(void*) { return true; }

extern "C" void fn_032b61a4(void*) {}

extern "C" void* fn_032b61a8(void*, void*) { return 0; }

extern "C" int fn_032b61b0(const void*) { return 0; }

extern "C" bool fn_032b61b8(void*, void*, void*) { return true; }

extern "C" void* fn_032b61c0(const void*) { return 0; }

extern "C" bool fn_032b61c8(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_032b61dc(void*) {}

extern "C" void* fn_032b61e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b61ec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd8c, data_10492c94, data_102a5a44, Token,
                            data_10485ed4, data_10486d3c, data_102a5a34, Token, data_10485ed0,
                            data_10486d38, data_102a5a24);

extern "C" bool fn_032b61f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
