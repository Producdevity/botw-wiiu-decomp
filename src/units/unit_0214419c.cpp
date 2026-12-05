#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02143eb4(const unsigned char*) { return false; }

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02143fa0(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

extern "C" unsigned char data_1002c08c[];

extern "C" unsigned char data_1002c09c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" void fn_02144120(void* self) {
    SafeString key;
    if (true) {
        fn_0221da1c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002c08c;
        fn_030e9b44(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1002c09c;
    }
    fn_030ea164(self, (char*)self + 28, &key);
}

extern "C" unsigned data_104a1798;

extern "C" float data_104a179c;

extern "C" float data_104a17a0;

extern "C" unsigned data_104a17a4;

extern "C" const float data_1002c0bc;

extern "C" const float data_1002c0c0;

extern "C" void fn_0214419c() {
    data_104a1798 = 0;
    data_104a179c = data_1002c0bc;
    data_104a17a0 = data_1002c0c0;
    data_104a17a4 = 0x8004efu;
}

extern "C" bool fn_021441dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021441e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021441f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02144200(void*) { return false; }

extern "C" bool fn_02144208(void*) { return false; }

extern "C" bool fn_02144210(void* p) { return true; }

extern "C" bool fn_02144218(void* p) { return false; }

extern "C" bool fn_02144220(void* p) { return false; }

extern "C" bool fn_02144228(void*) { return true; }

extern "C" void fn_02144230(void*) {}

extern "C" void* fn_02144234(void*, void*) { return 0; }

extern "C" int fn_0214423c(const void*) { return 0; }

extern "C" bool fn_02144244(void*, void*, void*) { return true; }

extern "C" void* fn_0214424c(const void*) { return 0; }

extern "C" bool fn_02144254(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02144268(void*) {}

extern "C" void* fn_0214426c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02144274(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487c88, data_10487c8c, data_1002c068, Pointer,
                            data_10487c80, data_10487c84, data_1002c058, Pointer, data_10485ed4,
                            data_10486d3c, data_1002c048, Pointer, data_10485ed0, data_10486d38,
                            data_1002c038);

extern "C" bool fn_0214427c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
