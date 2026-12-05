#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_022319d8(void* object, unsigned flags);

extern "C" void fn_02131ef8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022319d8, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_100290fc[];

extern "C" unsigned char data_100290f0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02232514(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02132278(void* self) {
    SafeString key;
    if (true) {
        fn_02232514(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100290fc;
        fn_030e9be0(self, (char*)self + 64, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100290f0;
    }
    fn_030e9aa8(self, (char*)self + 68, &key);
}

extern "C" unsigned data_104a0e58;

extern "C" float data_104a0e5c;

extern "C" float data_104a0e60;

extern "C" unsigned data_104a0e64;

extern "C" const float data_10029110;

extern "C" const float data_10029114;

extern "C" void fn_021322f4() {
    data_104a0e58 = 0;
    data_104a0e5c = data_10029110;
    data_104a0e60 = data_10029114;
    data_104a0e64 = 0x8004efu;
}

extern "C" bool fn_02132334(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02132340(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0213234c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02132358(void* p) { return false; }

extern "C" bool fn_02132360(void* p) { return false; }

extern "C" bool fn_02132368(void* p) { return true; }

extern "C" bool fn_02132370(void* p) { return false; }

extern "C" bool fn_02132378(void* p) { return false; }

extern "C" bool fn_02132380(void* p) { return true; }

extern "C" void* fn_0213238c(void*, void*) { return 0; }

extern "C" int fn_02132394(const void*) { return 0; }

extern "C" bool fn_0213239c(void* p) { return true; }

extern "C" void* fn_021323a4(const void*) { return 0; }

extern "C" bool fn_021323ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021323c0(void*) {}

extern "C" void* fn_021323c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021323cc(void*, const void*) { return true; }
