extern "C" unsigned fn_024b7524(void* p) { return *(unsigned*)((char*)p + 80); }

extern "C" unsigned char fn_024b752c(void* p) { return *((unsigned char*)p + 88); }

extern "C" int fn_024b7534(void* p) { return 2; }

struct Opaque_024b9f14 {
    unsigned char unknown_00[2116];
    unsigned char handle[108];
    int count;
    unsigned char unknown_8b4[1816];
    unsigned char context[16];
};
extern "C" bool fn_0378da88(void* context);

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_02b38a6c(void*, void*, int);

extern "C" void fn_024b9f14(Opaque_024b9f14* self) {
    if (fn_0378da88(self->handle)) {
        fn_02b38a6c(self->context, self->handle, 0);
        fn_0378da14(self->handle);
        self->count = 0;
    }
}

extern "C" unsigned fn_024ba380(void* context, void* member);

extern "C" unsigned fn_024ba540(void* context) {
    return fn_024ba380(context, static_cast<char*>(context) + 2116);
}

typedef float f32;

extern "C" void fn_0294e104(void*, int, int, float);

extern "C" float fn_0344a2c0(void*);

extern "C" void* fn_037966a8(void*);

extern "C" f32 data_100c60ac;

extern "C" void fn_024bae10(void* object) {
    void* owner;

    owner = fn_037966a8(object);
    if (owner != 0) {
        fn_0294e104(object, 1, 0, 2.0f * (fn_0344a2c0(owner) / data_100c60ac));
    }
}

extern "C" bool fn_024bc7a0(void* p) { return false; }

extern "C" bool fn_024bc7ac(void* p) { return false; }

extern "C" bool fn_024bc7b4(void* p) { return false; }

extern "C" bool fn_024bc7c4(void* p) { return false; }

extern "C" const float data_100c6108;

extern "C" float fn_024bc8b8(void* p) { return data_100c6108; }

extern "C" unsigned fn_024bcaa0(void* p) { return *(unsigned*)((char*)p + 4108); }

extern "C" bool fn_024bcafc(void* p) { return false; }

extern "C" bool fn_024bcb04(void* p) { return false; }
