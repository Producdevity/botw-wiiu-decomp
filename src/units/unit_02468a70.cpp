#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0362aee8(void*, void*);

extern "C" void fn_037988ac(void*, void*);

namespace {
struct OwnerEntryContext {
    void* owner;
    char unknown_4[0x10 - 4];
    unsigned char entry[0x9C];
    char member[1];
};
} // namespace

extern "C" void fn_024688f0(void* object) {
    OwnerEntryContext* self = static_cast<OwnerEntryContext*>(object);
    if (self->entry[0] != 0) {
        fn_037988ac(self->owner, self->entry);
    }
    fn_0362aee8(self->member, 0);
}

extern "C" unsigned char data_100bd284[];

extern "C" unsigned char data_100bd2b8[];

extern "C" unsigned char data_100bd28c[];

extern "C" unsigned char data_100bd2c4[];

extern "C" unsigned char data_100bd298[];

extern "C" unsigned char data_100bd2a4[];

extern "C" unsigned char data_100bd2d0[];

extern "C" unsigned char data_100bd2e4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct WindControl {
    unsigned char unknown_0[132];
    void* params[8];
};

extern "C" void fn_0246893c(WindControl* self) {
    SafeString key;
    const SafeString* k = &key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100bd284;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bd2b8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bd28c;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bd2c4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bd298;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bd2a4;
    }
    if (true) {
        fn_030e9d18(self, &self->params[5], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bd2d0;
    }
    if (true) {
        fn_030e9d18(self, &self->params[6], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bd2e4;
    }
    fn_030e9aa8(self, &self->params[7], k);
}

extern "C" unsigned data_104c9000;

extern "C" float data_104c9004;

extern "C" float data_104c9008;

extern "C" unsigned data_104c900c;

extern "C" const float data_100bd2f4;

extern "C" const float data_100bd2f8;

extern "C" void fn_02468a70() {
    data_104c9000 = 0;
    data_104c9004 = data_100bd2f4;
    data_104c9008 = data_100bd2f8;
    data_104c900c = 0x8004efu;
}

extern "C" bool fn_02468ab0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02468abc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02468ac8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02468ad4(void* p) { return false; }

extern "C" bool fn_02468adc(void* p) { return true; }

extern "C" bool fn_02468ae4(void* p) { return false; }

extern "C" bool fn_02468aec(void* p) { return false; }

extern "C" void* fn_02468af8(void*, void*) { return 0; }

extern "C" int fn_02468b00(const void*) { return 0; }

extern "C" bool fn_02468b08(void* p) { return true; }

extern "C" void* fn_02468b10(const void*) { return 0; }

extern "C" bool fn_02468b18(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02468b2c(void*) {}

extern "C" void* fn_02468b30(const void*, unsigned int) { return 0; }

extern "C" bool fn_02468b38(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104871d0, data_104871d4, data_100bd240, Token,
                            data_10485ed4, data_10486d3c, data_100bd230, Token, data_10485ed0,
                            data_10486d38, data_100bd220);

extern "C" bool fn_02468b40(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
