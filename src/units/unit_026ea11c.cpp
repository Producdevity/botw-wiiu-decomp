#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026e9e10(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026e9e64(void* p) { return true; }

extern "C" unsigned char data_10117ea0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_026ea0dc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10117ea0;
    }
    fn_030e9ff4(self, (char*)self + 32, &key);
}

extern "C" bool fn_026ea348(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026ea354(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026ea360(void* p) { return false; }

extern "C" bool fn_026ea368(void* p) { return false; }

extern "C" bool fn_026ea370(void* p) { return true; }

extern "C" bool fn_026ea378(void* p) { return false; }

extern "C" bool fn_026ea380(void* p) { return false; }

extern "C" bool fn_026ea388(void* p) { return true; }

extern "C" int fn_026ea3a0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026ea3a8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026ea3c8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026ea3d0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c7e4, data_1048c7e8, data_10117dfc, Token,
                            data_10485ed8, data_10486e88, data_10117dec, Token, data_10485ed0,
                            data_10486d38, data_10117ddc);

extern "C" bool fn_026ea3dc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
