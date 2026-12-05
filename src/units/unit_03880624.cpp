typedef int s32;

extern "C" void fn_0387fbec(void*, void*);

extern "C" void fn_0387fc5c(void*, void*, void*);

extern "C" void fn_0387fcdc(void* object, void* context) {
    struct {
        s32 f8;
    } sp;

    fn_0387fbec(object, &sp.f8);
    fn_0387fc5c(object, context, &sp.f8);
}

extern "C" unsigned data_1058cf3c;

extern "C" float data_1058cf40;

extern "C" float data_1058cf44;

extern "C" unsigned data_1058cf48;

extern "C" const float data_1032b820;

extern "C" const float data_1032b824;

extern "C" void fn_03880624() {
    data_1058cf3c = 0;
    data_1058cf40 = data_1032b820;
    data_1058cf44 = data_1032b824;
    data_1058cf48 = 0x8004efu;
}
