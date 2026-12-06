#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0241bd3c(void*);

extern "C" void fn_0294f720(void*, int, void*);

namespace {
struct OwnerTableContext {
    void* owner;
    char unknown_4[7];
    unsigned char flags_b;
    char* table_c;
    char unknown_10[0x54];
    char member_64[1];
};
} // namespace

extern "C" void fn_0241b694(void* self) {
    fn_0241bd3c(self);
    unsigned char flags = static_cast<OwnerTableContext*>(self)->flags_b & ~4;
    static_cast<OwnerTableContext*>(self)->flags_b = flags;
    fn_0294f720(static_cast<OwnerTableContext*>(self)->owner, 4,
                static_cast<OwnerTableContext*>(self)->member_64);
    (*reinterpret_cast<void (**)(void*)>(static_cast<OwnerTableContext*>(self)->table_c + 0x124))(
        self);
}

extern "C" bool fn_0241ba50(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0241ba5c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0241ba68(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0241ba74(void* p) { return false; }

extern "C" bool fn_0241ba7c(void* p) { return false; }

extern "C" bool fn_0241ba84(void* p) { return true; }

extern "C" bool fn_0241ba8c(void* p) { return false; }

extern "C" bool fn_0241ba94(void* p) { return false; }

extern "C" bool fn_0241ba9c(void* p) { return true; }

extern "C" void* fn_0241baa8(void*, void*) { return 0; }

extern "C" int fn_0241bab0(const void*) { return 0; }

extern "C" bool fn_0241bab8(void* p) { return true; }

extern "C" void* fn_0241bac0(const void*) { return 0; }

extern "C" bool fn_0241bac8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0241badc(void*) {}

extern "C" void* fn_0241bae0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0241bae8(void*, const void*) { return true; }

extern "C" float fn_0241baf4(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" const float data_100af4b0;

extern "C" float fn_0241bb00(void* p) { return data_100af4b0; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048a3e8, data_1048a3e4, data_100af484, Pointer,
                            data_10489c30, data_10489c34, data_100af44c, Pointer, data_10485ed4,
                            data_10486d3c, data_100af43c, Pointer, data_10485ed0, data_10486d38,
                            data_100af42c);

extern "C" bool fn_0241bb0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
