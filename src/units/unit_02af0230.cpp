#include "botw/runtime_type_chain.h"

extern "C" void* fn_02c1974c(void*, int);

namespace {
struct Entry {
    char unknown_0[0xC8];
    int value;
};

struct ManagerSlotContext {
    char unknown_0[8];
    void* manager;
    char unknown_c[0x34];
    unsigned int state;
    char unknown_44[0xC];
    int slot;
    char unknown_54[0x13A];
    unsigned short flags;
};
} // namespace

extern "C" int fn_02ae57dc(void* self) {
    switch (static_cast<ManagerSlotContext*>(self)->state) {
    case 2:
    case 10: {
        int slot = static_cast<ManagerSlotContext*>(self)->slot;
        if (slot >= 0) {
            void* entry = fn_02c1974c(static_cast<ManagerSlotContext*>(self)->manager, slot);
            if (entry != 0) {
                return ((Entry*)entry)->value;
            }
        }
        return -1;
    }
    case 6:
        if ((static_cast<ManagerSlotContext*>(self)->flags >> 8) & 1) {
            int slot = static_cast<ManagerSlotContext*>(self)->slot;
            if (slot >= 0) {
                void* entry = fn_02c1974c(static_cast<ManagerSlotContext*>(self)->manager, slot);
                if (entry != 0) {
                    return ((Entry*)entry)->value;
                }
            }
        }
        return -1;
    default:
        return -1;
    }
}

extern "C" int fn_02c17e84(void*, int);

extern "C" int fn_02ae9668(void* object) {
    if (fn_02c17e84(object, 0x800) != 0 || fn_02c17e84(object, 0x20) != 0 ||
        fn_02c17e84(object, 0x100) != 0 || fn_02c17e84(object, 0x80) != 0) {
        return 0;
    }
    return 1;
}

extern "C" bool fn_02af0590(void* p) { return true; }

extern "C" unsigned fn_02af059c(void* p) { return *(unsigned*)((char*)p + 44); }

extern "C" unsigned fn_02af05a4(void* p) { return *(unsigned*)((char*)p + 48); }

extern "C" unsigned fn_02af05ac(void* p) { return *(unsigned*)((char*)p + 52); }

extern "C" unsigned fn_02af05b4(void* p) { return *(unsigned*)((char*)p + 60); }

extern "C" bool fn_02af05bc(void* p) { return false; }

extern "C" bool fn_02af05c8(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486254, data_10486510, data_101a8838, Token,
                            data_1048624c, data_104864ac, data_101a87b0, Token, data_1048623c,
                            data_104864a8, data_101a8790);

extern "C" bool fn_02af05d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_02af06bc(void* p) { return 7; }

extern "C" int fn_02af06c4(void* p) { return 40; }

extern "C" bool fn_02af06cc(void* p) { return false; }
