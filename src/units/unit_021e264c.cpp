#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_021e2058(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" unsigned char data_1004aa18[];

extern "C" unsigned char data_1004aa00[];

extern "C" unsigned char data_1004aa08[];

extern "C" unsigned char data_1004aa24[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_030ea03c(void*, void*, void*);

struct ForkAddCalcScaleMapUnit {
    unsigned char unknown_0[24];
    void* params[4];
};

extern "C" void fn_021e2590(ForkAddCalcScaleMapUnit* self) {
    SafeString key;
    SafeString* k = &key;
    fn_0221da1c(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_1004aa18;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004aa00;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004aa08;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004aa24;
    }
    fn_030ea03c(self, &self->params[3], k);
}

extern "C" unsigned data_104aaaec;

extern "C" float data_104aaaf0;

extern "C" float data_104aaaf4;

extern "C" unsigned data_104aaaf8;

extern "C" const float data_1004aa30;

extern "C" const float data_1004aa34;

extern "C" void fn_021e264c() {
    data_104aaaec = 0;
    data_104aaaf0 = data_1004aa30;
    data_104aaaf4 = data_1004aa34;
    data_104aaaf8 = 0x8004efu;
}

extern "C" bool fn_021e268c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e2698(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e26a4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e26b0(void* p) { return false; }

extern "C" bool fn_021e26b8(void* p) { return false; }

extern "C" bool fn_021e26c0(void* p) { return true; }

extern "C" bool fn_021e26c8(void* p) { return false; }

extern "C" bool fn_021e26d0(void* p) { return false; }

extern "C" bool fn_021e26d8(void* p) { return true; }

extern "C" void* fn_021e26e4(void*, void*) { return 0; }

extern "C" int fn_021e26ec(const void*) { return 0; }

extern "C" bool fn_021e26f4(void* p) { return true; }

extern "C" void* fn_021e26fc(const void*) { return 0; }

extern "C" bool fn_021e2704(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e2718(void*) {}

extern "C" void* fn_021e271c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e2724(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104887ac, data_104887b0, data_1004a9e8, Pointer,
                            data_10487c80, data_10487c84, data_1004a9d8, Pointer, data_10485ed4,
                            data_10486d3c, data_1004a9c8, Pointer, data_10485ed0, data_10486d38,
                            data_1004a9b8);

extern "C" bool fn_021e272c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
