namespace {}

extern "C" bool fn_0313cd4c(int value) {
    return value != 15 && value != 16 && value != 17 && value != 41 && value != 28 && value != 20;
}

extern "C" bool fn_0313cdb0(int value) { return value == 28 || value == 26; }

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_0311f8b8(void*, int);

extern "C" u8 fn_0313da64(void** objectSlot) {
    s32 result;
    void* object;

    object = *objectSlot;
    result = 0;
    if ((object != 0) && (fn_0311f8b8(object, 0) == 0)) {
        result = 1;
    }
    return result;
}

namespace {
struct Owner {
    char padding_0[4];
    void* child;
};
} // namespace

extern "C" u8 fn_0313dab0(void* object) {
    Owner* owner = (Owner*)object;
    s32 result;
    void* child;

    child = owner->child;
    result = 0;
    if ((child != 0) && (fn_0311f8b8(child, 1) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" void fn_0313dea8(void*, void*, void*, int) {}

namespace {
struct Object {
    unsigned char padding_0[48];
    int state;
};
} // namespace

extern "C" void fn_0313e670(Object* object, int value) {
    if (object->state == 0)
        object->state = value;
}

extern "C" void fn_0313e890(unsigned char* obj) {
    unsigned char* target = *(unsigned char**)(obj + 48);
    if (target != 0) {
        target[27] = 1;
    }
}

extern "C" void fn_0313e964(unsigned char* obj) {
    unsigned char* target = *(unsigned char**)(obj + 48);
    if (target != 0) {
        target[31] = 1;
    }
}
