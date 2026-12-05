#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" bool fn_02160b08(void* p) { return false; }

extern "C" void fn_0215fa04(void* object, unsigned flags);

extern "C" void fn_02160ba8(void* object, unsigned flags) {
    teardown::destroy<fn_0215fa04, 0, 0>(object, flags);
}

extern "C" unsigned char data_1003202c[];

extern "C" unsigned char data_1003203c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0215facc(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02160d18(void* self) {
    SafeString key;
    if (true) {
        fn_0215facc(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1003202c;
        fn_030e9be0(self, (char*)self + 212, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1003203c;
    }
    fn_030e9be0(self, (char*)self + 216, &key);
}

extern "C" unsigned data_104a31b8;

extern "C" float data_104a31bc;

extern "C" float data_104a31c0;

extern "C" unsigned data_104a31c4;

extern "C" const float data_10032048;

extern "C" const float data_1003204c;

extern "C" void fn_02160d94() {
    data_104a31b8 = 0;
    data_104a31bc = data_10032048;
    data_104a31c0 = data_1003204c;
    data_104a31c4 = 0x8004efu;
}

extern "C" bool fn_02160dd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02160de0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02160dec(void* p) { return false; }

extern "C" bool fn_02160df4(void* p) { return false; }

extern "C" bool fn_02160dfc(void* p) { return true; }

extern "C" bool fn_02160e04(void* p) { return false; }

extern "C" bool fn_02160e0c(void* p) { return false; }

extern "C" bool fn_02160e14(void* p) { return true; }

extern "C" void* fn_02160e20(void*, void*) { return 0; }

extern "C" int fn_02160e28(const void*) { return 0; }

extern "C" bool fn_02160e30(void* p) { return true; }

extern "C" void* fn_02160e38(const void*) { return 0; }

extern "C" bool fn_02160e40(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02160e54(void*) {}

extern "C" void* fn_02160e58(const void*, unsigned int) { return 0; }

extern "C" bool fn_02160e60(void*, const void*) { return true; }

extern "C" unsigned fn_02160e68(void* p) { return *(unsigned*)(*(char**)((char*)p + 24) + 0); }

extern "C" bool fn_02160e74(const unsigned char*) { return false; }
