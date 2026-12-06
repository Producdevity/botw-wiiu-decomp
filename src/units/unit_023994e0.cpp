#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_02345624(void*, void*);

extern "C" bool fn_03713060(void*, unsigned, float, int);

extern "C" void fn_037946f0(void*, int, int, int, int, float);

extern "C" float data_1009882c;

extern "C" int data_10098830;

namespace {
struct Owner {
    char unknown_0[0x26C];
    float value_26c;
    char unknown_270[0x124];
    void* target;
};

struct OwnerSourceContext {
    Owner* owner;
    char unknown_4[0x14];
    float* source;
    float value_1c;
};
} // namespace

extern "C" void fn_02399398(void* self, void* arg) {
    fn_037946f0(self, (int)&data_10098830, 0, 0, 0, data_1009882c);
    Owner* owner = static_cast<OwnerSourceContext*>(self)->owner;
    fn_03713060(owner->target, 9, owner->value_26c, 0);
    fn_02345624(self, arg);
    static_cast<OwnerSourceContext*>(self)->value_1c =
        *static_cast<OwnerSourceContext*>(self)->source;
}

extern "C" unsigned data_104becb8;

extern "C" float data_104becbc;

extern "C" float data_104becc0;

extern "C" unsigned data_104becc4;

extern "C" const float data_10098848;

extern "C" const float data_1009884c;

extern "C" void fn_023994e0() {
    data_104becb8 = 0;
    data_104becbc = data_10098848;
    data_104becc0 = data_1009884c;
    data_104becc4 = 0x8004efu;
}

extern "C" bool fn_02399520(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239952c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02399538(void*) { return false; }

extern "C" bool fn_02399540(void*) { return false; }

extern "C" bool fn_02399548(void* p) { return true; }

extern "C" bool fn_02399550(void*, void*) { return true; }

extern "C" bool fn_02399558(void* p) { return false; }

extern "C" bool fn_02399560(void* p) { return false; }

extern "C" bool fn_02399568(void*) { return true; }

extern "C" void fn_02399570(void*) {}

extern "C" void* fn_02399574(void*, void*) { return 0; }

extern "C" int fn_0239957c(const void*) { return 0; }

extern "C" bool fn_02399584(void*, void*, void*) { return true; }

extern "C" void* fn_0239958c(const void*) { return 0; }

extern "C" bool fn_02399594(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023995a8(void*) {}

extern "C" void* fn_023995ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_023995b4(void*, const void*) { return true; }
