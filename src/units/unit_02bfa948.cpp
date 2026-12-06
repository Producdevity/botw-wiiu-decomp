#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef signed char s8;

extern "C" void fn_02bf9c8c(void*);

extern "C" void fn_02bf9d18(void*);

extern "C" void fn_02bfa158(void*);

namespace {
struct ResetFlagTarget {
    char unknown_0[0xC0];
    s8 flag;
};
} // namespace

extern "C" void fn_02bfa41c(void* object) {
    fn_02bf9c8c(object);
    fn_02bf9d18(object);
    fn_02bfa158(object);
    static_cast<ResetFlagTarget*>(object)->flag = 0;
}

extern "C" bool fn_02bfaa08(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bfaa14(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bfaa20(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bfaa2c(void* p) { return false; }

extern "C" bool fn_02bfaa34(void* p) { return false; }

extern "C" bool fn_02bfaa3c(void* p) { return true; }

extern "C" bool fn_02bfaa44(void* p) { return false; }

extern "C" bool fn_02bfaa4c(void* p) { return false; }

extern "C" bool fn_02bfaa54(void* p) { return true; }

extern "C" void* fn_02bfaa60(void*, void*) { return 0; }

extern "C" int fn_02bfaa68(const void*) { return 0; }

extern "C" bool fn_02bfaa70(void* p) { return true; }

extern "C" void* fn_02bfaa78(const void*) { return 0; }

extern "C" bool fn_02bfaa80(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bfaa94(void*) {}

extern "C" void* fn_02bfaa98(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bfaaa0(void*, const void*) { return true; }

extern "C" bool fn_02bfaaa8(void* p) { return true; }

extern "C" bool fn_02bfaab4(void* p) { return false; }

extern "C" bool fn_02bfaabc(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fcdc, data_10490634, data_101bd0e8, Pointer,
                            data_1048fbdc, data_10490534, data_101bd0d8, Pointer, data_10485ed4,
                            data_10486d3c, data_101bd0c8, Pointer, data_10485ed0, data_10486d38,
                            data_101bd0b8);

extern "C" bool fn_02bfaac4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
