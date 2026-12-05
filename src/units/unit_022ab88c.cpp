#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022e176c(void* object, unsigned flags);

extern "C" void fn_022ab5e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_022e176c, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1007244c[];

extern "C" unsigned char data_10072464[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022e139c(void* arg0);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_022ab810(void* self) {
    SafeString key;
    if (true) {
        fn_022e139c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1007244c;
        fn_030e9be0(self, (char*)self + 220, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10072464;
    }
    fn_030e9be0(self, (char*)self + 224, &key);
}

extern "C" unsigned data_104b367c;

extern "C" float data_104b3680;

extern "C" float data_104b3684;

extern "C" unsigned data_104b3688;

extern "C" const float data_10072480;

extern "C" const float data_10072484;

extern "C" void fn_022ab88c() {
    data_104b367c = 0;
    data_104b3680 = data_10072480;
    data_104b3684 = data_10072484;
    data_104b3688 = 0x8004efu;
}

extern "C" bool fn_022ab8cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ab8d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ab8e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ab8f0(void* p) { return false; }

extern "C" bool fn_022ab8f8(void* p) { return false; }

extern "C" bool fn_022ab900(void* p) { return true; }

extern "C" bool fn_022ab908(void* p) { return false; }

extern "C" bool fn_022ab910(void* p) { return false; }

extern "C" bool fn_022ab918(void* p) { return true; }

extern "C" void* fn_022ab924(void*, void*) { return 0; }

extern "C" int fn_022ab92c(const void*) { return 0; }

extern "C" bool fn_022ab934(void* p) { return true; }

extern "C" void* fn_022ab93c(const void*) { return 0; }

extern "C" bool fn_022ab944(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ab958(void*) {}

extern "C" void* fn_022ab95c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ab964(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104896a8, data_104896ac, data_1007242c, Pointer,
                            data_104896a0, data_104896a4, data_1007241c, Pointer, data_10489698,
                            data_1048969c, data_1007240c, Token, data_10485ed4, data_10486d3c,
                            data_100723fc, Token, data_10485ed0, data_10486d38, data_100723ec);

extern "C" bool fn_022ab974(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
