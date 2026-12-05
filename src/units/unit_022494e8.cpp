#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02247144(void* object, unsigned flags);

extern "C" void fn_022488b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02247144, 0, 0>(object, release_flags);
}

extern "C" bool fn_0224953c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02249548(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02249554(void* p) { return false; }

extern "C" bool fn_0224955c(void* p) { return false; }

extern "C" bool fn_02249564(void* p) { return true; }

extern "C" bool fn_0224956c(void* p) { return false; }

extern "C" bool fn_02249574(void* p) { return false; }

extern "C" bool fn_0224957c(void* p) { return true; }

extern "C" void* fn_02249588(void*, void*) { return 0; }

extern "C" int fn_02249590(const void*) { return 0; }

extern "C" bool fn_02249598(void* p) { return true; }

extern "C" void* fn_022495a0(const void*) { return 0; }

extern "C" bool fn_022495a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022495bc(void*) {}

extern "C" void* fn_022495c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02249778(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488fcc, data_10488fd0, data_10060864, Pointer,
                            data_10488fc0, data_10488fc4, data_10060854, Pointer, data_10485ed4,
                            data_10486d3c, data_10060844, Pointer, data_10485ed0, data_10486d38,
                            data_10060834);

extern "C" bool fn_0224978c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
