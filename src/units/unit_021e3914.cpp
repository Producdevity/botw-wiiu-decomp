#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1004b018[];

extern "C" void* fn_021e36f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004b018;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned char*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e3760(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_021e37b4(void*, void*) { return true; }

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_1004affc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021e38d4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004affc;
    }
    fn_030ea23c(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104aab30;

extern "C" float data_104aab34;

extern "C" float data_104aab38;

extern "C" unsigned data_104aab3c;

extern "C" const float data_1004b010;

extern "C" const float data_1004b014;

extern "C" void fn_021e3914() {
    data_104aab30 = 0;
    data_104aab34 = data_1004b010;
    data_104aab38 = data_1004b014;
    data_104aab3c = 0x8004efu;
}

extern "C" bool fn_021e3954(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e3960(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e396c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e3978(void*) { return false; }

extern "C" bool fn_021e3980(void*) { return false; }

extern "C" bool fn_021e3988(void* p) { return true; }

extern "C" bool fn_021e3990(void* p) { return false; }

extern "C" bool fn_021e3998(void* p) { return false; }

extern "C" bool fn_021e39a0(void*) { return true; }

extern "C" void fn_021e39a8(void*) {}

extern "C" void* fn_021e39ac(void*, void*) { return 0; }

extern "C" int fn_021e39b4(const void*) { return 0; }

extern "C" bool fn_021e39bc(void*, void*, void*) { return true; }

extern "C" void* fn_021e39c4(const void*) { return 0; }

extern "C" bool fn_021e39cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e39e0(void*) {}

extern "C" void* fn_021e39e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e39ec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104887dc, data_104887e0, data_1004afdc, Token,
                            data_10485ed4, data_10486d3c, data_1004afcc, Token, data_10485ed0,
                            data_10486d38, data_1004afbc);

extern "C" bool fn_021e39f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
