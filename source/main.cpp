#include <switch.h>
#include <cstdio>

struct Sockets {
    Sockets() { socketInitializeDefault(); }
    ~Sockets() { socketExit(); }
};

struct Console {
    Console() { consoleInit(nullptr); }
    ~Console() { consoleExit(nullptr); }
};


int main(int argc, char* argv[]){

    Sockets sockets;
    Console console;

    nxlinkStdioForDebug();

    printf("TESTEUR DE MANETTE - appuie sur + pour quitter\n");

    padConfigureInput(1, HidNpadStyleSet_NpadStandard); // Configuration de la manette
    PadState pad; // État de la manette
    padInitializeDefault(&pad); // Initialisation

    while(appletMainLoop()){
        padUpdate(&pad);
        u64 kDown = padGetButtonsDown(&pad);
        

        if(kDown & HidNpadButton_Plus) break;
    
        consoleUpdate(nullptr);
    }

    return 0;
}