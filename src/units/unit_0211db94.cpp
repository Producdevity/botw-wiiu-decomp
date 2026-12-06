#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0379c1b4(void* owner, void* value, void* extra);

extern "C" void fn_02c19bfc(void* resource);

namespace {
struct OwnerResourceHolder {
    void* owner;
    char unknown_4[0x28];
    void* resource_2c;
};
} // namespace

extern "C" void fn_0211db44(void* object) {
    fn_0379c1b4(static_cast<OwnerResourceHolder*>(object)->owner, reinterpret_cast<void*>(0x20), 0);
    void* resource = static_cast<OwnerResourceHolder*>(object)->resource_2c;
    if (resource != 0) {
        fn_02c19bfc(resource);
        static_cast<OwnerResourceHolder*>(object)->resource_2c = 0;
    }
}

extern "C" bool fn_0211dbe8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211dbf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0211dc00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0211dc0c(void* p) { return false; }

extern "C" bool fn_0211dc14(void* p) { return false; }

extern "C" bool fn_0211dc1c(void* p) { return true; }

extern "C" bool fn_0211dc24(void* p) { return true; }

extern "C" bool fn_0211dc2c(void* p) { return false; }

extern "C" bool fn_0211dc34(void* p) { return false; }

extern "C" bool fn_0211dc3c(void* p) { return true; }

extern "C" void* fn_0211dc48(void*, void*) { return 0; }

extern "C" int fn_0211dc50(const void*) { return 0; }

extern "C" bool fn_0211dc58(void* p) { return true; }

extern "C" void* fn_0211dc60(const void*) { return 0; }

extern "C" bool fn_0211dc68(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0211dc7c(void*) {}

extern "C" void* fn_0211dc80(const void*, unsigned int) { return 0; }

extern "C" bool fn_0211dc88(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487a68, data_10487a6c, data_10026cd0, Pointer,
                            data_10487130, data_10487158, data_10026cc0, Pointer, data_10485ed4,
                            data_10486d3c, data_10026cb0, Pointer, data_10485ed0, data_10486d38,
                            data_10026ca0);

extern "C" bool fn_0211dc90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
