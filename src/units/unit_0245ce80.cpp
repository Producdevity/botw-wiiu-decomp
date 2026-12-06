#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_0245ca08(void* p) { return true; }

extern "C" void fn_02b616bc(void*, void*);

extern "C" void fn_02b616f0(void*, void*);

extern "C" void* fn_037966a8(void*);

namespace {
struct Holder {
    void* target;
    unsigned char unknown_4[0x28];
    unsigned char member[1];
};
} // namespace

extern "C" void fn_0245cc48(void** object) {
    Holder* self = reinterpret_cast<Holder*>(object);
    void* target = self->target;
    fn_02b616f0(self->member, target);
    fn_02b616bc(self->member, fn_037966a8(target));
}

extern "C" unsigned char data_100baee4[];

extern "C" unsigned char data_100baef4[];

extern "C" unsigned char data_100baed8[];

extern "C" unsigned char data_100baf00[];

extern "C" unsigned char data_100baf10[];

extern "C" unsigned char data_100baf24[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

struct WaterFloatBase {
    unsigned char unknown_0[16];
    void* params[6];
};

extern "C" void fn_0245cc9c(WaterFloatBase* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_100baee4;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100baef4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100baed8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100baf00;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100baf10;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100baf24;
    }
    fn_030e9d18(self, &self->params[5], &key);
}

extern "C" bool fn_0245ced4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245cee0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245ceec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245cef8(void* p) { return false; }

extern "C" bool fn_0245cf00(void* p) { return false; }

extern "C" bool fn_0245cf08(void* p) { return true; }

extern "C" bool fn_0245cf10(void* p) { return false; }

extern "C" bool fn_0245cf18(void* p) { return false; }

extern "C" bool fn_0245cf20(void* p) { return true; }

extern "C" void* fn_0245cf2c(void*, void*) { return 0; }

extern "C" int fn_0245cf34(const void*) { return 0; }

extern "C" bool fn_0245cf3c(void* p) { return true; }

extern "C" void* fn_0245cf44(const void*) { return 0; }

extern "C" bool fn_0245cf4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245cf60(void*) {}

extern "C" void* fn_0245cf64(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245cf6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104875b8, data_104875bc, data_100baebc, Token,
                            data_10485ed4, data_10486d3c, data_100baeac, Token, data_10485ed0,
                            data_10486d38, data_100bae9c);

extern "C" bool fn_0245cf74(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
