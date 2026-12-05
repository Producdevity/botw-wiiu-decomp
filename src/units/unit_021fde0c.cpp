#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021fdaa8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_021fdbd8(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" unsigned char data_10050e0c[];

extern "C" unsigned char data_10050e14[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_021fdd98(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10050e0c;
        fn_030e9b44(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10050e14;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_021fde6c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021fde78(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021fde84(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021fde90(void* p) { return false; }

extern "C" bool fn_021fde98(void* p) { return false; }

extern "C" bool fn_021fdea0(void* p) { return true; }

extern "C" bool fn_021fdea8(void* p) { return false; }

extern "C" bool fn_021fdeb0(void* p) { return false; }

extern "C" bool fn_021fdeb8(void* p) { return true; }

extern "C" void* fn_021fdec4(void*, void*) { return 0; }

extern "C" int fn_021fdecc(const void*) { return 0; }

extern "C" bool fn_021fded4(void* p) { return true; }

extern "C" void* fn_021fdedc(const void*) { return 0; }

extern "C" bool fn_021fdee4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021fdef8(void*) {}

extern "C" void* fn_021fdefc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fdf04(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488a44, data_10488a48, data_10050de8, Token,
                            data_10485ed4, data_10486d3c, data_10050dd8, Token, data_10485ed0,
                            data_10486d38, data_10050dc8);

extern "C" bool fn_021fdf0c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
