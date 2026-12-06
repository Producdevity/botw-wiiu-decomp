#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02944638(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0294468c(void* p) { return true; }

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_1016c5d0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02944c68(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1016c5d0;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" bool fn_02944e08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02944e14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02944e20(void* p) { return false; }

extern "C" bool fn_02944e28(void* p) { return false; }

extern "C" bool fn_02944e30(void* p) { return true; }

extern "C" bool fn_02944e38(void* p) { return false; }

extern "C" bool fn_02944e40(void* p) { return false; }

extern "C" bool fn_02944e48(void* p) { return true; }

extern "C" int fn_02944e60(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02944e68(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02944e88(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02944e90(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048e0ec, data_1048e0e8, data_1016c584, Token,
                            data_10485ed8, data_10486e88, data_1016c574, Token, data_10485ed0,
                            data_10486d38, data_1016c564);

extern "C" bool fn_02944e9c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
