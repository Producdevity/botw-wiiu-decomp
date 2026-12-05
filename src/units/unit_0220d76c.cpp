#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0220d544(void* p) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0220d5c4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0220d618(void*, void*) { return true; }

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_10054518[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0220d72c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10054518;
    }
    fn_030e9be0(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104aca78;

extern "C" float data_104aca7c;

extern "C" float data_104aca80;

extern "C" unsigned data_104aca84;

extern "C" const float data_10054520;

extern "C" const float data_10054524;

extern "C" void fn_0220d76c() {
    data_104aca78 = 0;
    data_104aca7c = data_10054520;
    data_104aca80 = data_10054524;
    data_104aca84 = 0x8004efu;
}

extern "C" bool fn_0220d7ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0220d7b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0220d7c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0220d7d0(void*) { return false; }

extern "C" bool fn_0220d7d8(void*) { return false; }

extern "C" bool fn_0220d7e0(void* p) { return true; }

extern "C" bool fn_0220d7e8(void* p) { return false; }

extern "C" bool fn_0220d7f0(void* p) { return false; }

extern "C" bool fn_0220d7f8(void*) { return true; }

extern "C" void fn_0220d800(void*) {}

extern "C" void* fn_0220d804(void*, void*) { return 0; }

extern "C" int fn_0220d80c(const void*) { return 0; }

extern "C" bool fn_0220d814(void*, void*, void*) { return true; }

extern "C" void* fn_0220d81c(const void*) { return 0; }

extern "C" bool fn_0220d824(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0220d838(void*) {}

extern "C" void* fn_0220d83c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220d844(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488b78, data_10488b7c, data_10054504, Token,
                            data_10485ed4, data_10486d3c, data_100544f4, Token, data_10485ed0,
                            data_10486d38, data_100544e4);

extern "C" bool fn_0220d84c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
