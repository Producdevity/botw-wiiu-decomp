#include "botw/teardown.h"

extern "C" unsigned char data_1028b514[];

extern "C" void fn_0317f8b8(void* owner, void* node);

struct OwnedNode {
    char unknown_0[0xc];
    void* owner;
    void* vtable;
};

extern "C" void fn_03180688(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        OwnedNode* node = static_cast<OwnedNode*>(object);
        node->vtable = data_1028b514;
        void* owner = node->owner;
        if (owner)
            fn_0317f8b8(owner, object);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_1054b818;

extern "C" float data_1054b81c;

extern "C" float data_1054b820;

extern "C" unsigned data_1054b824;

extern "C" const float data_1028b50c;

extern "C" const float data_1028b510;

extern "C" void fn_031806f0() {
    data_1054b818 = 0;
    data_1054b81c = data_1028b50c;
    data_1054b820 = data_1028b510;
    data_1054b824 = 0x8004efu;
}
