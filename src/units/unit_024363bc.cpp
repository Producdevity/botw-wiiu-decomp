#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_022e764c(void* object, unsigned flags);

extern "C" void fn_02435744(void* object, unsigned flags) {
    teardown::destroy<fn_022e764c, 0, 0>(object, flags);
}

extern "C" bool fn_024365e4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02436628(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02436634(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02436640(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0243664c(void*) { return false; }

extern "C" bool fn_02436654(void*) { return false; }

extern "C" bool fn_0243665c(void* p) { return false; }

extern "C" bool fn_02436664(void* p) { return false; }

extern "C" bool fn_0243666c(void*) { return true; }

extern "C" void fn_02436674(void*) {}

extern "C" void* fn_02436678(void*, void*) { return 0; }

extern "C" int fn_02436680(const void*) { return 0; }

extern "C" bool fn_02436688(void*, void*, void*) { return true; }

extern "C" void* fn_02436690(const void*) { return 0; }

extern "C" bool fn_02436698(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024366ac(void*) {}

extern "C" void* fn_024366b0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02436848(void*, const void*) { return true; }

extern "C" unsigned fn_02436854(void* p) { return *(unsigned*)((char*)p + 124); }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_0243685c, Token, data_1048ad50, data_1048ad4c,
                            data_100b47b4, Token, data_104899ac, data_104899b0, data_100b47a4,
                            Pointer, data_104899a4, data_104899a8, data_100b4784, Token,
                            data_1048999c, data_104899a0, data_100b4774, Token, data_10487130,
                            data_10487158, data_100b4744, Pointer, data_10485ed4, data_10486d3c,
                            data_100b4734, Token, data_10485ed0, data_10486d38, data_100b4724);

extern "C" bool fn_0243685c(const void*, const RuntimeTag* other) {
    return RuntimeType_0243685c::isDerivedFrom(other);
}
