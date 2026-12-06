extern "C" bool fn_0330928c(void* p) { return false; }

extern "C" bool fn_03309294(void* p) { return false; }

extern "C" bool fn_0330929c(void* p) { return false; }

extern "C" void fn_033092a4(void* p, float v) { *(float*)((char*)p + 444) = v; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_033092e0(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_033093b4(int value, void* object, float x) {
    *(float*)((char*)object + 468) = x;
}

extern "C" void fn_033095a0(int value, void* object, int index) {
    *(unsigned char*)((char*)object + 485) = index;
}

extern "C" void fn_033095a8(int value, void* object, float x) {
    *(float*)((char*)object + 472) = x;
}

extern "C" void fn_033095b0(int value, void* object, void* other) {
    *(float*)((char*)object + 476) = *(float*)other;
    *(float*)((char*)object + 480) = *(float*)((char*)other + 4);
}

typedef int s32;

extern "C" void fn_03308924(void);

namespace {
struct Target {
    unsigned char unknown_0[0x104];
    s32 state;
};

struct Entity {
    unsigned char unknown_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_0330be60(void* self) {
    Target* target;
    Entity* entity = (Entity*)self;

    if (entity != 0) {
        target = (Target*)((void* (*)())entity->vtable[263])();
        if ((target != 0) && (target->state == 1)) {
            fn_03308924();
        }
    }
}
