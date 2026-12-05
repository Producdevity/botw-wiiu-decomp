extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags);

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02119174(void* object, unsigned flags) {
    if (object) {
        unsigned char* bytes = static_cast<unsigned char*>(object);
        void* handle = bytes + 0x1c;
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(bytes + 0x38), 2);
        fn_0378da14(handle);
        fn_030eb73c(bytes + 4, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned data_1049fb84;

extern "C" float data_1049fb88;

extern "C" float data_1049fb8c;

extern "C" unsigned data_1049fb90;

extern "C" const float data_10026184;

extern "C" const float data_10026188;

extern "C" void fn_021191e8() {
    data_1049fb84 = 0;
    data_1049fb88 = data_10026184;
    data_1049fb8c = data_10026188;
    data_1049fb90 = 0x8004efu;
}
