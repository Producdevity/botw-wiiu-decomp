#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023fd8f0(void* p) { return true; }

extern "C" void fn_02344914(void*, void*);

extern "C" void fn_023fd8f8(void* self, void* params) { fn_02344914(self, params); }

extern "C" int fn_023fdfec(void* object) { return (*(int*)object) + 504; }

extern "C" unsigned data_104c4c70;

extern "C" float data_104c4c74;

extern "C" float data_104c4c78;

extern "C" unsigned data_104c4c7c;

extern "C" const float data_100a9c80;

extern "C" const float data_100a9c84;

extern "C" void fn_023fdff8() {
    data_104c4c70 = 0;
    data_104c4c74 = data_100a9c80;
    data_104c4c78 = data_100a9c84;
    data_104c4c7c = 0x8004efu;
}

extern "C" bool fn_023fe038(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<10>(owner, output, key);
}

extern "C" bool fn_023fe07c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023fe088(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023fe094(void* p) { return false; }

extern "C" bool fn_023fe09c(void* p) { return false; }

extern "C" bool fn_023fe0a4(void* p) { return true; }

extern "C" bool fn_023fe0ac(void* p) { return false; }

extern "C" bool fn_023fe0b4(void* p) { return false; }

extern "C" bool fn_023fe0bc(void* p) { return true; }

extern "C" void* fn_023fe0c8(void*, void*) { return 0; }

extern "C" int fn_023fe0d0(const void*) { return 0; }

extern "C" bool fn_023fe0d8(void* p) { return true; }

extern "C" void* fn_023fe0e0(const void*) { return 0; }

extern "C" bool fn_023fe0e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023fe0fc(void*) {}

extern "C" void* fn_023fe100(const void*, unsigned int) { return 0; }

extern "C" bool fn_023fe298(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN7(StopASIgniteRuntimeType, Token, data_1048a98c, data_1048a988,
                            data_100a9bc0, Token, data_104877bc, data_104877c0, data_100a9bb0,
                            Pointer, data_1048739c, data_104873a0, data_100a9ba0, Token,
                            data_10487388, data_10487384, data_100a9b90, Token, data_10487130,
                            data_10487158, data_100a9b80, Pointer, data_10485ed4, data_10486d3c,
                            data_100a9b70, Token, data_10485ed0, data_10486d38, data_100a9b60);

extern "C" bool fn_023fe2f0(const void*, const RuntimeTag* other) {
    return StopASIgniteRuntimeType::isDerivedFrom(other);
}
