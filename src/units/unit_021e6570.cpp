#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e6314(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021e6368(void*, void*) { return true; }

extern "C" void fn_021e652c(void*) {}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_1004bce8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021e6530(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004bce8;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104aabd0;

extern "C" float data_104aabd4;

extern "C" float data_104aabd8;

extern "C" unsigned data_104aabdc;

extern "C" const float data_1004bcf0;

extern "C" const float data_1004bcf4;

extern "C" void fn_021e6570() {
    data_104aabd0 = 0;
    data_104aabd4 = data_1004bcf0;
    data_104aabd8 = data_1004bcf4;
    data_104aabdc = 0x8004efu;
}

extern "C" bool fn_021e65b0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e65bc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e65c8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e65d4(void*) { return false; }

extern "C" bool fn_021e65dc(void*) { return false; }

extern "C" bool fn_021e65e4(void* p) { return true; }

extern "C" bool fn_021e65ec(void* p) { return false; }

extern "C" bool fn_021e65f4(void* p) { return false; }

extern "C" bool fn_021e65fc(void*) { return true; }

extern "C" void fn_021e6604(void*) {}

extern "C" void* fn_021e6608(void*, void*) { return 0; }

extern "C" int fn_021e6610(const void*) { return 0; }

extern "C" bool fn_021e6618(void*, void*, void*) { return true; }

extern "C" void* fn_021e6620(const void*) { return 0; }

extern "C" bool fn_021e6628(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e663c(void*) {}

extern "C" void* fn_021e6640(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e6648(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048882c, data_10488830, data_1004bcc8, Token,
                            data_10485ed4, data_10486d3c, data_1004bcb8, Token, data_10485ed0,
                            data_10486d38, data_1004bca8);

extern "C" bool fn_021e6650(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
