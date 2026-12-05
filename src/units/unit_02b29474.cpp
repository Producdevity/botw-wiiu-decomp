typedef unsigned short u16;

typedef int s32;

namespace {
struct VirtualObject {
    char padding_0[0xE8];
    void* const* vtable;
};

struct Info {
    char padding_0[0x18];
    u16 flags;
};
} // namespace

extern "C" s32 fn_02b29278(void** object) {
    void* owner = *object;
    void* const* vtable = ((VirtualObject*)owner)->vtable;
    Info* info = ((Info * (*)(void*)) vtable[261])(owner);
    s32 result = 0;
    if (info != 0) {
        result = info->flags & 1;
    }
    return result;
}

extern "C" unsigned data_1050a690;

extern "C" float data_1050a694;

extern "C" float data_1050a698;

extern "C" unsigned data_1050a69c;

extern "C" const float data_101ac400;

extern "C" const float data_101ac404;

extern "C" void fn_02b29474() {
    data_1050a690 = 0;
    data_1050a694 = data_101ac400;
    data_1050a698 = data_101ac404;
    data_1050a69c = 0x8004efu;
}
