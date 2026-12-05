#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009341c[];

extern "C" void* fn_0237a4b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009341c;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0237a520(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0237a574(void*, void*) { return true; }

extern "C" void fn_0237a748(void*) {}

extern "C" unsigned char data_100933f8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_0237a74c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100933f8;
    }
    fn_030e9ff4(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104bcd68;

extern "C" float data_104bcd6c;

extern "C" float data_104bcd70;

extern "C" unsigned data_104bcd74;

extern "C" const float data_10093414;

extern "C" const float data_10093418;

extern "C" void fn_0237a78c() {
    data_104bcd68 = 0;
    data_104bcd6c = data_10093414;
    data_104bcd70 = data_10093418;
    data_104bcd74 = 0x8004efu;
}

extern "C" bool fn_0237a7cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0237a7d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0237a7e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0237a7f0(void*) { return false; }

extern "C" bool fn_0237a7f8(void*) { return false; }

extern "C" bool fn_0237a800(void* p) { return true; }

extern "C" bool fn_0237a808(void* p) { return false; }

extern "C" bool fn_0237a810(void* p) { return false; }

extern "C" bool fn_0237a818(void*) { return true; }

extern "C" void fn_0237a820(void*) {}

extern "C" void* fn_0237a824(void*, void*) { return 0; }

extern "C" int fn_0237a82c(const void*) { return 0; }

extern "C" bool fn_0237a834(void*, void*, void*) { return true; }

extern "C" void* fn_0237a83c(const void*) { return 0; }

extern "C" bool fn_0237a844(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0237a858(void*) {}

extern "C" void* fn_0237a85c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0237a864(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a260, data_1048a264, data_100933c4, Token,
                            data_10485ed4, data_10486d3c, data_100933b4, Token, data_10485ed0,
                            data_10486d38, data_100933a4);

extern "C" bool fn_0237a86c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
