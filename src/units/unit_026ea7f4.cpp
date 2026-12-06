#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_026ea530(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_026ea584(void* p) { return true; }

extern "C" unsigned char data_1011808c[];

extern "C" unsigned char data_10118078[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_026ea780(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1011808c;
        fn_030ea0cc(self, (char*)self + 32, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10118078;
    }
    fn_030ea0cc(self, (char*)self + 36, &key);
}

extern "C" bool fn_026ea834(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_026ea840(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_026ea84c(void* p) { return false; }

extern "C" bool fn_026ea854(void* p) { return false; }

extern "C" bool fn_026ea85c(void* p) { return true; }

extern "C" bool fn_026ea864(void* p) { return false; }

extern "C" bool fn_026ea86c(void* p) { return false; }

extern "C" bool fn_026ea874(void* p) { return true; }

extern "C" int fn_026ea88c(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_026ea894(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_026ea8b4(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_026ea8bc(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c7ec, data_1048c7f0, data_10117ff8, Token,
                            data_10485ed8, data_10486e88, data_10117fe8, Token, data_10485ed0,
                            data_10486d38, data_10117fd8);

extern "C" bool fn_026ea8c8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
