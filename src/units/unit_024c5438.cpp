#include "botw/pointer_array_accessors.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_037b7d90(void* object, unsigned flags);

extern "C" void fn_024c4ad8(void* object, unsigned flags) {
    teardown::destroy<fn_037b7d90, 0, 0>(object, flags);
}

extern "C" bool fn_024c4b2c(void*, void*) { return true; }

struct ActorMatrix {
    unsigned char unknown_0[532];
    float row1Col3;
};

struct AirOctaFlyUp {
    const ActorMatrix* actor;
    unsigned char unknown_04[40];
    float airOctaY;
};

extern "C" void* fn_024c4b34(void* self);

extern "C" void fn_024c4674(void* dataMgr);

extern "C" void fn_037b8284(void* receiver, const void* key, void* value);

extern "C" const float data_100c8050;

extern "C" int data_100c8054;

extern "C" void fn_024c4bb8(void* self) {
    AirOctaFlyUp* octa = static_cast<AirOctaFlyUp*>(self);
    void* dataMgr = fn_024c4b34(self);
    if (dataMgr != 0) {
        *reinterpret_cast<float*>(static_cast<char*>(dataMgr) + 216) = data_100c8050;
        fn_024c4674(dataMgr);
    }
    octa->airOctaY = octa->actor->row1Col3;
    fn_037b8284(self, &data_100c8054, 0);
}

typedef unsigned int u32;

extern "C" void* fn_024c4b34(void* self);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" void fn_030ea2cc(void*);

extern "C" const char data_100c80bc[];

extern "C" bool fn_024c5324(void* self, void** message) {
    void* const* vt1;
    void* const* vt2;
    u32* type = ((u32 * (*)(void**))(vt1 = *(void* const**)message)[9])(message);
    if (*type == 0x080000c8U) {
        u32* user_data = ((u32 * (*)(void**))(vt2 = *(void* const**)message)[11])(message);
        void* data_mgr = fn_024c4b34(self);
        if (user_data != 0 && data_mgr != 0) {
            switch (*user_data) {
            case 3:
                fn_037b8284(self, data_100c80bc, 0);
                break;
            case 4:
                fn_030ea2cc(self);
                break;
            }
        }
        return true;
    }
    return false;
}

extern "C" bool fn_024c548c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_024c54d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024c54dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024c54e8(void*) { return false; }

extern "C" bool fn_024c54f0(void*) { return false; }

extern "C" bool fn_024c54f8(void* p) { return true; }

extern "C" bool fn_024c5500(void* p) { return false; }

extern "C" bool fn_024c5508(void*) { return true; }

extern "C" void fn_024c5510(void*) {}

extern "C" int fn_024c56b0(const void* object) { return pointer_array_accessors::count(object); }

extern "C" void* fn_024c56b8(const void* object, unsigned int index) {
    return pointer_array_accessors::at(object, index);
}

extern "C" bool fn_024c56d8(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_024c56e0(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b1cc, data_1048b1d0, data_100c8020, Token,
                            data_10485ed8, data_10486e88, data_100c8010, Token, data_10485ed0,
                            data_10486d38, data_100c8000);

extern "C" bool fn_024c56ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
