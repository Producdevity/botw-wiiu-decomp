#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02065f80(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02065fd4(void*) { return true; }

extern "C" void fn_02c19c50(void*, void*);

extern "C" void fn_02c1a178(void*, void*, void*);

namespace {
struct OwnerFieldHolder {
    void* owner;
    char unknown_4[0x3C];
    char field_40;
};
} // namespace

extern "C" void fn_0206622c(void** object) {
    OwnerFieldHolder* self = reinterpret_cast<OwnerFieldHolder*>(object);
    fn_02c19c50(self->owner, &self->field_40);
    fn_02c1a178(self->owner, &self->field_40, 0);
}

extern "C" unsigned data_1049ab48;

extern "C" float data_1049ab4c;

extern "C" float data_1049ab50;

extern "C" unsigned data_1049ab54;

extern "C" const float data_1000a5e0;

extern "C" const float data_1000a5e4;

extern "C" void fn_02066464() {
    data_1049ab48 = 0;
    data_1049ab4c = data_1000a5e0;
    data_1049ab50 = data_1000a5e4;
    data_1049ab54 = 0x8004efu;
}

extern "C" bool fn_020664a4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020664b0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020664bc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020664c8(void*) { return false; }

extern "C" bool fn_020664d0(void*) { return false; }

extern "C" bool fn_020664d8(void*) { return true; }

extern "C" bool fn_020664e0(void*) { return false; }

extern "C" bool fn_020664e8(void*) { return false; }

extern "C" bool fn_020664f0(void*) { return true; }

extern "C" void* fn_020664fc(void*, void*) { return 0; }

extern "C" int fn_02066504(const void*) { return 0; }

extern "C" bool fn_0206650c(void*) { return true; }

extern "C" void* fn_02066514(const void*) { return 0; }

extern "C" bool fn_0206651c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02066530(void*) {}

extern "C" void* fn_02066534(const void*, unsigned int) { return 0; }

extern "C" bool fn_0206653c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d40, data_10486d44, data_1000a4e8, Token,
                            data_10485ed4, data_10486d3c, data_1000a4d8, Token, data_10485ed0,
                            data_10486d38, data_1000a4c8);

extern "C" bool fn_02066544(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
