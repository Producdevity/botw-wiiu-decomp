#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_0213ee88(void*);

namespace {
struct SlotPointerOwner {
    char unknown_0[0x64];
    void** slot_64;
};
} // namespace

extern "C" int fn_0213f520(void* object) {
    if (fn_0213ee88(object) != 0) {
        *static_cast<SlotPointerOwner*>(object)->slot_64 = static_cast<char*>(object) + 0xD4;
        return 1;
    }
    return 0;
}

extern "C" bool fn_0213ffe4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0213fff0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0213fffc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02140008(void* p) { return false; }

extern "C" bool fn_02140010(void* p) { return false; }

extern "C" bool fn_02140018(void* p) { return true; }

extern "C" bool fn_02140020(void* p) { return false; }

extern "C" bool fn_02140028(void* p) { return false; }

extern "C" bool fn_02140030(void* p) { return true; }

extern "C" void* fn_0214003c(void*, void*) { return 0; }

extern "C" int fn_02140044(const void*) { return 0; }

extern "C" bool fn_0214004c(void* p) { return true; }

extern "C" void* fn_02140054(const void*) { return 0; }

extern "C" bool fn_0214005c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02140070(void*) {}

extern "C" void* fn_02140074(const void*, unsigned int) { return 0; }

extern "C" bool fn_0214007c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487c58, data_10487c5c, data_1002b5e8, Pointer,
                            data_10487c40, data_10487c44, data_1002b578, Pointer, data_10487c38,
                            data_10487c3c, data_1002b568, Token, data_10485ed4, data_10486d3c,
                            data_1002b558, Token, data_10485ed0, data_10486d38, data_1002b548);

extern "C" bool fn_02140084(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
