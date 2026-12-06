#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_027fe104(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_027fe158(void* p) { return true; }

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_10139d88[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_027fe404(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10139d88;
    }
    fn_030e9b44(self, (char*)self + 32, &key);
}

extern "C" bool fn_027fe66c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_027fe678(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_027fe684(void* p) { return false; }

extern "C" bool fn_027fe68c(void* p) { return false; }

extern "C" bool fn_027fe694(void* p) { return true; }

extern "C" bool fn_027fe69c(void* p) { return false; }

extern "C" bool fn_027fe6a4(void* p) { return false; }

extern "C" bool fn_027fe6ac(void* p) { return true; }

extern "C" int fn_027fe6c4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_027fe6cc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_027fe6ec(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_027fe6f4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d0d0, data_1048d0d4, data_10139d00, Token,
                            data_10485ed8, data_10486e88, data_10139cf0, Token, data_10485ed0,
                            data_10486d38, data_10139ce0);

extern "C" bool fn_027fe700(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
