#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_0263af4c(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_0263afa0(void* p) { return true; }

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_100fd414[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0263b438(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100fd414;
    }
    fn_030ea23c(self, (char*)self + 32, &key);
}

extern "C" bool fn_0263b7ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0263b7b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0263b7c4(void*) { return false; }

extern "C" bool fn_0263b7cc(void*) { return false; }

extern "C" bool fn_0263b7d4(void* p) { return true; }

extern "C" bool fn_0263b7dc(void* p) { return false; }

extern "C" bool fn_0263b7e4(void* p) { return false; }

extern "C" bool fn_0263b7ec(void*) { return true; }

extern "C" void fn_0263b7f4(void*) {}

extern "C" int fn_0263b804(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_0263b80c(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_0263b82c(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_0263b834(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048c0e4, data_1048c0e8, data_100fd340, Token,
                            data_10485ed8, data_10486e88, data_100fd330, Token, data_10485ed0,
                            data_10486d38, data_100fd320);

extern "C" bool fn_0263b840(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
