#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02468c04(void* p) { return true; }

extern "C" void fn_02181ae8(void* object, unsigned flags);

extern "C" void fn_02468d28(void* object, unsigned flags) {
    teardown::destroy<fn_02181ae8, 0, 0>(object, flags);
}

extern "C" bool fn_0246963c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02469648(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02469654(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02469660(void* p) { return false; }

extern "C" bool fn_02469668(void* p) { return false; }

extern "C" bool fn_02469670(void* p) { return true; }

extern "C" bool fn_02469678(void* p) { return false; }

extern "C" bool fn_02469680(void* p) { return false; }

extern "C" bool fn_02469688(void* p) { return true; }

extern "C" void* fn_02469694(void*, void*) { return 0; }

extern "C" int fn_0246969c(const void*) { return 0; }

extern "C" bool fn_024696a4(void* p) { return true; }

extern "C" void* fn_024696ac(const void*) { return 0; }

extern "C" bool fn_024696b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024696c8(void*) {}

extern "C" void* fn_024696cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_024696d4(void*, const void*) { return true; }

extern "C" unsigned fn_024696dc(void* p) { return *(unsigned*)(*(char**)((char*)p + 28) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a0ac, data_1048a0b0, data_100bd438, Pointer,
                            data_10487c38, data_10487c3c, data_100bd428, Pointer, data_10485ed4,
                            data_10486d3c, data_100bd418, Pointer, data_10485ed0, data_10486d38,
                            data_100bd408);

extern "C" bool fn_024696e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
