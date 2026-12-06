#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" int fn_02309a80() { return 1; }

extern "C" void fn_023fe62c(void*);

extern "C" void fn_03793fcc(void*);

namespace {
struct VirtualSlotDispatchTarget {
    char unknown_0[0xC];
    void* const* vtable_c;
};
} // namespace

extern "C" void fn_02309b14(void* object) {
    fn_03793fcc((char*)object + 0x2C);
    reinterpret_cast<int (*)(void*)>(static_cast<VirtualSlotDispatchTarget*>(object)->vtable_c[67])(
        object);
    fn_023fe62c(object);
}

extern "C" void fn_029509ac(void*);

extern "C" void fn_023fe894(void*);

extern "C" void fn_02309b60(int* self) {
    fn_029509ac((void*)*self);
    fn_023fe894(self);
}

extern "C" unsigned char data_10080c68[];

extern "C" unsigned char data_10080c5c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023fe630(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02309b98(void* self) {
    SafeString key;
    if (true) {
        fn_023fe630(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10080c68;
        fn_030e9be0(self, (char*)self + 36, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10080c5c;
    }
    fn_030e9be0(self, (char*)self + 40, &key);
}

extern "C" bool fn_02309cc4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02309cd0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02309cdc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02309ce8(void* p) { return false; }

extern "C" bool fn_02309cf0(void* p) { return false; }

extern "C" bool fn_02309cf8(void* p) { return true; }

extern "C" bool fn_02309d00(void* p) { return false; }

extern "C" bool fn_02309d08(void* p) { return false; }

extern "C" bool fn_02309d10(void* p) { return true; }

extern "C" void* fn_02309d1c(void*, void*) { return 0; }

extern "C" int fn_02309d24(const void*) { return 0; }

extern "C" bool fn_02309d2c(void* p) { return true; }

extern "C" void* fn_02309d34(const void*) { return 0; }

extern "C" bool fn_02309d3c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02309d50(void*) {}

extern "C" void* fn_02309d54(const void*, unsigned int) { return 0; }

extern "C" bool fn_02309d5c(void*, const void*) { return true; }
