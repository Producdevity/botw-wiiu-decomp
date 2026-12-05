#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021cecf4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10045cbc[];

extern "C" unsigned char data_10045cb4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_021cf274(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10045cbc;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10045cb4;
    }
    fn_030e9aa8(self, (char*)self + 20, &key);
}

extern "C" bool fn_021cf510(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_021cf51c(void* p) { return false; }

extern "C" bool fn_021cf524(void* p) { return false; }

extern "C" bool fn_021cf52c(void* p) { return true; }

extern "C" bool fn_021cf534(void* p) { return true; }

extern "C" bool fn_021cf53c(void* p) { return false; }

extern "C" bool fn_021cf544(void* p) { return false; }

extern "C" bool fn_021cf54c(void* p) { return true; }

extern "C" void* fn_021cf558(void*, void*) { return 0; }

extern "C" int fn_021cf560(const void*) { return 0; }

extern "C" bool fn_021cf568(void* p) { return true; }

extern "C" void* fn_021cf570(const void*) { return 0; }

extern "C" bool fn_021cf578(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021cf58c(void*) {}

extern "C" void* fn_021cf590(const void*, unsigned int) { return 0; }

extern "C" bool fn_021cf598(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488620, data_1048861c, data_10045c48, Pointer,
                            data_10487130, data_10487158, data_10045c38, Pointer, data_10485ed4,
                            data_10486d3c, data_10045c28, Pointer, data_10485ed0, data_10486d38,
                            data_10045c18);

extern "C" bool fn_021cf5a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
