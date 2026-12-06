#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_0220926c(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" unsigned char data_10053718[];

extern "C" unsigned char data_10053728[];

extern "C" unsigned char data_10053704[];

extern "C" unsigned char data_10053740[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" void fn_030ea284(void*, void*, void*);

struct ForkGanonBeastWeakPoint {
    unsigned char unknown_0[24];
    void* params[4];
};

extern "C" void fn_022094c8(ForkGanonBeastWeakPoint* self) {
    SafeString key;
    SafeString* k = &key;
    fn_0221da1c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10053718;
    if (true) {
        fn_030e9b44(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10053728;
    }
    if (true) {
        fn_030ea23c(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10053704;
    }
    if (true) {
        fn_030ea284(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10053740;
    }
    fn_030ea284(self, &self->params[3], k);
}

extern "C" unsigned data_104ac760;

extern "C" float data_104ac764;

extern "C" float data_104ac768;

extern "C" unsigned data_104ac76c;

extern "C" const float data_10053754;

extern "C" const float data_10053758;

extern "C" void fn_02209584() {
    data_104ac760 = 0;
    data_104ac764 = data_10053754;
    data_104ac768 = data_10053758;
    data_104ac76c = 0x8004efu;
}

extern "C" bool fn_02209794(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022097a0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022097ac(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022097b8(void* p) { return false; }

extern "C" bool fn_022097c0(void* p) { return false; }

extern "C" bool fn_022097c8(void* p) { return true; }

extern "C" bool fn_022097d0(void* p) { return false; }

extern "C" bool fn_022097d8(void* p) { return false; }

extern "C" bool fn_022097e0(void* p) { return true; }

extern "C" void* fn_022097ec(void*, void*) { return 0; }

extern "C" int fn_022097f4(const void*) { return 0; }

extern "C" bool fn_022097fc(void* p) { return true; }

extern "C" void* fn_02209804(const void*) { return 0; }

extern "C" bool fn_0220980c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02209820(void*) {}

extern "C" void* fn_02209824(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220982c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488b30, data_10488b34, data_100536e4, Pointer,
                            data_10487c80, data_10487c84, data_1005365c, Pointer, data_10485ed4,
                            data_10486d3c, data_1005364c, Pointer, data_10485ed0, data_10486d38,
                            data_1005363c);

extern "C" bool fn_02209834(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
