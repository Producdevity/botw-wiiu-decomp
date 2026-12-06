extern "C" const float data_10187ad4;

extern "C" bool fn_02a22d90(void* p) { return *(float*)((char*)p + 192) > data_10187ad4; }

typedef unsigned char u8;

typedef int s32;

struct ProcLink;

extern "C" void fn_0378c734(ProcLink*);

extern "C" int fn_0378c7b0(void*);

extern "C" void* fn_037b5e8c(void*, const void*, void*, void*, int, int, int);

extern "C" char* data_1047c2b8;

extern "C" void* data_10463788;

extern "C" void* data_10463f6c;

namespace {
struct Table {
    char unknown_0[0x10];
    void* handler;
};

struct LinkValidOwner {
    char unknown_0[0xE4];
    s32 link;
    u8 valid;
};
} // namespace

extern "C" void fn_02a22e2c(void* object) {
    if (static_cast<LinkValidOwner*>(object)->link != 0 ||
        static_cast<LinkValidOwner*>(object)->valid != 0) {
        if (fn_0378c7b0(&static_cast<LinkValidOwner*>(object)->link) != 0) {
            fn_0378c734(reinterpret_cast<ProcLink*>(&static_cast<LinkValidOwner*>(object)->link));
            fn_037b5e8c(data_1047c2b8, data_10463788, ((Table*)data_10463f6c)->handler,
                        &static_cast<LinkValidOwner*>(object)->link, 0, 0, 2);
        }
    } else {
        fn_037b5e8c(data_1047c2b8, data_10463788, ((Table*)data_10463f6c)->handler,
                    &static_cast<LinkValidOwner*>(object)->link, 0, 0, 2);
    }
}

extern "C" int fn_02a22a60(void*, void*);

extern "C" void fn_02a23ca4(void*, void*);

extern "C" bool fn_0378da88(void*);

extern "C" void fn_02a23ce0(void* object, void* other) {
    if (fn_0378da88(other) != 0) {
        fn_02a23ca4(object, (void*)(fn_02a22a60(object, other)));
    }
}

extern "C" void fn_02a240a0(void*);

extern "C" int fn_030dff10(void*, void*);

extern "C" int fn_030e005c(void*, void*);

struct ProcAccessor;

extern "C" void* fn_030e0414(const ProcAccessor*);

extern "C" void fn_03626870(void*, void*, void*, void*, int);

namespace {
struct Owner {
    char unknown_0[0x58];
    char sender[0x94];
    char key[1];
};
} // namespace

extern "C" void fn_02a244dc(void* object, struct ProcAccessor* accessor) {
    int message;
    if (fn_030dff10(accessor, ((Owner*)object)->key) == 0) {
        fn_02a240a0(object);
        if (fn_030e005c(accessor, ((Owner*)object)->key) != 0) {
            message = 0x080000B6;
            fn_03626870(((Owner*)object)->sender, fn_030e0414(accessor), &message, 0, 1);
        }
    }
}
