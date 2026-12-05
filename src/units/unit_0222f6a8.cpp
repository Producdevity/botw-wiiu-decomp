#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" float fn_0222f0e4(void* p) { return *(float*)((char*)p + 172); }

extern "C" void fn_0222a804(void* object, unsigned flags);

extern "C" void fn_0222f1a4(void* object, unsigned flags) {
    teardown::destroy<fn_0222a804, 0, 0>(object, flags);
}

extern "C" unsigned data_104ae4a4;

extern "C" float data_104ae4a8;

extern "C" float data_104ae4ac;

extern "C" unsigned data_104ae4b0;

extern "C" const float data_1005ca10;

extern "C" const float data_1005ca14;

extern "C" void fn_0222f6a8() {
    data_104ae4a4 = 0;
    data_104ae4a8 = data_1005ca10;
    data_104ae4ac = data_1005ca14;
    data_104ae4b0 = 0x8004efu;
}

extern "C" bool fn_0222f6e8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0222f72c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222f738(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0222f744(void* p) { return false; }

extern "C" bool fn_0222f74c(void* p) { return false; }

extern "C" bool fn_0222f754(void* p) { return true; }

extern "C" bool fn_0222f75c(void* p) { return false; }

extern "C" bool fn_0222f764(void* p) { return false; }

extern "C" bool fn_0222f76c(void* p) { return true; }

extern "C" void* fn_0222f778(void*, void*) { return 0; }

extern "C" int fn_0222f780(const void*) { return 0; }

extern "C" bool fn_0222f788(void* p) { return true; }

extern "C" void* fn_0222f790(const void*) { return 0; }

extern "C" bool fn_0222f798(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0222f7ac(void*) {}

extern "C" void* fn_0222f7b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0222f948(void*, const void*) { return true; }

extern "C" unsigned char fn_0222f950(void* p) {
    return *(unsigned char*)(*(char**)((char*)p + 92) + 0);
}

extern "C" bool fn_0222f95c(void* p) { return false; }

extern "C" float fn_0222f964(void* p) { return *(float*)(*(char**)((char*)p + 80) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104882a8, data_104882a4, data_1005c9b0, Pointer,
                            data_104882a0, data_1048829c, data_1005c9a0, Pointer, data_10485ed4,
                            data_10486d3c, data_1005c990, Pointer, data_10485ed0, data_10486d38,
                            data_1005c980);

extern "C" bool fn_0222f970(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
