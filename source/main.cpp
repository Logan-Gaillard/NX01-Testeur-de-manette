#include <switch.h>
#include <cstdio>

#define LOG(fmt, ...) fprintf(stderr, "[LOG] " fmt "\n" __VA_OPT__(,) __VA_ARGS__)

struct Sockets {
    Sockets() { socketInitializeDefault(); }
    ~Sockets() { socketExit(); }
};

struct Console {
    Console() { consoleInit(nullptr); }
    ~Console() { consoleExit(nullptr); }
};

struct Buttons {
    u64 mask;
    const char* name;
};

const Buttons BUTTONS[] = {
    {HidNpadButton_A, "A"},
    {HidNpadButton_B, "B"},
    {HidNpadButton_X, "X"},
    {HidNpadButton_Y, "Y"},
    {HidNpadButton_L, "L"},
    {HidNpadButton_R, "R"},
    {HidNpadButton_ZL, "ZL"},
    {HidNpadButton_ZR, "ZR"},
    {HidNpadButton_Plus, "+"},
    {HidNpadButton_Minus, "-"},
    {HidNpadButton_Up, "Up"},
    {HidNpadButton_Down, "Down"},
    {HidNpadButton_Left, "Left"},
    {HidNpadButton_Right, "Right"},
    {HidNpadButton_StickL, "Stick L"},
    {HidNpadButton_StickR, "Stick R"}
};

bool isKeyDown(u64 padGetButtonsDown, Buttons button) {
    return (padGetButtonsDown & button.mask);
}

bool isKeyHeld(u64 padGetButtons, Buttons button) {
    return (padGetButtons & button.mask);
}

template<typename... Args>
void printFromIndex(int32_t i, const char* msg, Args... args){
    printf("\x1b[%i;1H", i);
    printf(msg, args...);
}


int main(int argc, char* argv[]){

    Sockets sockets;
    Console console;

    nxlinkStdioForDebug();

    LOG("Démarrage de l'application...");
    printf("TESTEUR DE MANETTE - appuie sur + ET - pour quitter\n");

    padConfigureInput(1, HidNpadStyleSet_NpadStandard); // Configuration de la manette
    PadState pad; // État de la manette
    padInitializeDefault(&pad); // Initialisation

    const char* lastKDown = nullptr;

    while(appletMainLoop()){
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);
        u64 kHeld = padGetButtons(&pad);

        HidAnalogStickState leftStick = padGetStickPos(&pad, 0);
        HidAnalogStickState rightStick = padGetStickPos(&pad, 1);
        
        for (size_t i = 0; i < sizeof(BUTTONS) / sizeof(BUTTONS[0]); ++i) {
            const Buttons& button = BUTTONS[i];
            printFromIndex(3 + i, "[%s] %s", isKeyDown(kDown, button) ? "-" : isKeyHeld(kHeld, button) ? "X" : " ", button.name);
        }

        printFromIndex(20, "Sticks :");

        printFromIndex(22, "Left stick : X:%i Y:%i            ", leftStick.x, leftStick.y);
        printFromIndex(23, "Left stick : X:%i Y:%i            ", rightStick.x, rightStick.y);

        if((kHeld & HidNpadButton_Plus) && (kHeld & HidNpadButton_Minus)){
            LOG("Fermeture de l'application...");
            break;
        }
    
        consoleUpdate(nullptr);
    }

    return 0;
}