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

    while(appletMainLoop()){
        consoleUpdate(nullptr);
    }

    return 0;
}