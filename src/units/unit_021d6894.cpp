#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021d54c0(void* object, unsigned flags);

extern "C" void fn_021d6674(void* object, unsigned flags) {
    teardown::destroy<fn_021d54c0, 0, 0>(object, flags);
}

extern "C" void fn_021d5860(void*);

extern "C" void fn_02b62e04(void*);

extern "C" float data_1004770c;

namespace {
struct SourceValueTracker {
    void* owner;
    char unknown_4[0x90];
    float* source;
    char unknown_98[4];
    float value_9C;
    float value_A0;
    float value_A4;
    char active;
};
} // namespace

extern "C" void fn_021d66cc(void* self) {
    float value = *static_cast<SourceValueTracker*>(self)->source;
    static_cast<SourceValueTracker*>(self)->value_A4 = data_1004770c;
    static_cast<SourceValueTracker*>(self)->value_A0 = value;
    if (self != 0) {
        static_cast<SourceValueTracker*>(self)->active = 0;
    }
    static_cast<SourceValueTracker*>(self)->value_9C = value;
    fn_021d5860(self);
    fn_02b62e04(static_cast<SourceValueTracker*>(self)->owner);
}

extern "C" unsigned char data_10047710[];

extern "C" unsigned char data_1004772c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021d5a2c(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_021d672c(void* self) {
    SafeString key;
    if (true) {
        fn_021d5a2c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10047710;
        fn_030e9be0(self, (char*)self + 148, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004772c;
    }
    fn_030e9d18(self, (char*)self + 152, &key);
}

extern "C" bool fn_021d68e8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d68f4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d6900(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d690c(void* p) { return false; }

extern "C" bool fn_021d6914(void* p) { return false; }

extern "C" bool fn_021d691c(void* p) { return true; }

extern "C" bool fn_021d6924(void* p) { return false; }

extern "C" bool fn_021d692c(void* p) { return false; }

extern "C" bool fn_021d6934(void* p) { return true; }

extern "C" void* fn_021d6940(void*, void*) { return 0; }

extern "C" int fn_021d6948(const void*) { return 0; }

extern "C" bool fn_021d6950(void* p) { return true; }

extern "C" void* fn_021d6958(const void*) { return 0; }

extern "C" bool fn_021d6960(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d6974(void*) {}

extern "C" void* fn_021d6978(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d6980(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10488694, data_10488698, data_100476f8, Pointer,
                            data_10488688, data_10488684, data_100476e8, Pointer, data_10488680,
                            data_1048867c, data_100476d8, Token, data_10485ed4, data_10486d3c,
                            data_100476c8, Token, data_10485ed0, data_10486d38, data_100476b8);

extern "C" bool fn_021d698c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
