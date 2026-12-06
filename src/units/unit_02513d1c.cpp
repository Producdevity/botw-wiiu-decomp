#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_02513a74(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_02513ac8(void*, void*) { return true; }

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_100d4aa4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02513cdc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100d4aa4;
    }
    fn_030e9be0(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104cea70;

extern "C" float data_104cea74;

extern "C" float data_104cea78;

extern "C" unsigned data_104cea7c;

extern "C" const float data_100d4ab4;

extern "C" const float data_100d4ab8;

extern "C" void fn_02513d1c() {
    data_104cea70 = 0;
    data_104cea74 = data_100d4ab4;
    data_104cea78 = data_100d4ab8;
    data_104cea7c = 0x8004efu;
}

extern "C" bool fn_02513d5c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02513d68(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02513d74(void*) { return false; }

extern "C" bool fn_02513d7c(void*) { return false; }

extern "C" bool fn_02513d84(void* p) { return true; }

extern "C" bool fn_02513d8c(void* p) { return false; }

extern "C" bool fn_02513d94(void* p) { return false; }

extern "C" bool fn_02513d9c(void*) { return true; }

extern "C" void fn_02513da4(void*) {}

extern "C" int fn_02513db4(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_02513dbc(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_02513ddc(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02513de4(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b63c, data_1048b640, data_100d4a70, Token,
                            data_10485ed8, data_10486e88, data_100d4a60, Token, data_10485ed0,
                            data_10486d38, data_100d4a50);

extern "C" bool fn_02513df0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
