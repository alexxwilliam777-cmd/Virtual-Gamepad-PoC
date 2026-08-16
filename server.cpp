#include<iostream>
#include<string>
#include<WinSock2.h>
#include<ws2tcpip.h>
#include <ViGEm/Client.h>
#include "Protocol.h"

#pragma comment (lib, "ws2_32.lib");

using namespace std;

int main(){
    PVIGEM_CLIENT client = vigem_alloc();
    if(client == nullptr){
        cout << "vigem_alloc() failed" << endl;
        return 1;
    }

    VIGEM_ERROR err = vigem_connect(client);

    if(!VIGEM_SUCCESS (err)){
        cout << "vigem_connect(client) failed" << endl;
        return 1;
    }

    PVIGEM_TARGET pad = vigem_target_x360_alloc();

    err = vigem_target_add(client, pad);

    if (!VIGEM_SUCCESS (err)){
        cout << "vigem_target_add(client, pad) failed" << endl;
        return 1;
    }

    WSADATA wsaDATA;
    if(WSAStartup(MAKEWORD(2, 2), &wsaDATA)!=0){
        cout << "Couldn't initialize winsock2" << endl;
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(0);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    sockaddr_in assignedAddr;
    int Addrlen = sizeof(assignedAddr);
    getsockname(serverSocket, (sockaddr*)&assignedAddr, &Addrlen);
    int activeInputPort = ntohs(assignedAddr.sin_port);

    cout << "Input port secured at " << activeInputPort << endl;

    SOCKET discoverySocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    sockaddr_in discoveryAddr;
    discoveryAddr.sin_family = AF_INET;
    discoveryAddr.sin_addr.s_addr = INADDR_ANY;

    int boundport = -1;

    for (int port = 50000; port <= 50020; port++){
        discoveryAddr.sin_port = htons(port);

        if(bind(discoverySocket, (sockaddr*)&discoveryAddr, sizeof(discoveryAddr))!=SOCKET_ERROR){
            boundport = port;
        }
    }

    sockaddr_in clientAddr;
    int clientAddrLen = sizeof(clientAddr);
    char buffer[1024] = {0};

    recvfrom(discoverySocket, buffer, sizeof(buffer) - 1, 0, (sockaddr*)&clientAddr, &clientAddrLen);
    cout << "Broadcast Received!" << endl;

    string reply = to_string(activeInputPort);
    sendto(discoverySocket, reply.c_str(), (int)reply.length(), 0, (sockaddr*)&clientAddr, clientAddrLen);

    ControllerState IncomingState;

    XUSB_REPORT report;

    while(true){
        int bytesReceived = recvfrom(serverSocket, (char*)&IncomingState, sizeof(ControllerState), 0, (sockaddr*)&clientAddr, &clientAddrLen);

        if (bytesReceived == sizeof(ControllerState)){
            XUSB_REPORT_INIT(&report);

            if (IncomingState.buttons & BTN_DPAD_UP) report.wButtons |= XUSB_GAMEPAD_DPAD_UP;
            if (IncomingState.buttons & BTN_DPAD_DOWN) report.wButtons |= XUSB_GAMEPAD_DPAD_DOWN;
            if (IncomingState.buttons & BTN_DPAD_LEFT) report.wButtons |= XUSB_GAMEPAD_DPAD_LEFT;
            if (IncomingState.buttons & BTN_DPAD_RIGHT) report.wButtons |= XUSB_GAMEPAD_DPAD_RIGHT;
            
            if(IncomingState.buttons & BTN_Y) report.wButtons |= XUSB_GAMEPAD_Y;
            if(IncomingState.buttons & BTN_X) report.wButtons |= XUSB_GAMEPAD_X;
            if(IncomingState.buttons & BTN_A) report.wButtons |= XUSB_GAMEPAD_A;
            if(IncomingState.buttons & BTN_B) report.wButtons |= XUSB_GAMEPAD_B;

            report.bLeftTrigger = IncomingState.leftTrigger;
            report.bRightTrigger = IncomingState.rightTrigger;
            report.sThumbLX = IncomingState.leftThumbX; 
            report.sThumbLY = IncomingState.leftThumbY;
            report.sThumbRX = IncomingState.rightThumbX;
            report.sThumbRY = IncomingState.rightThumbY;

            vigem_target_x360_update(client, pad, report);
        }
    }

    vigem_target_remove(client, pad);
    vigem_target_free(pad);
    vigem_disconnect(client);
    vigem_free(client);
    closesocket(serverSocket);
    closesocket(discoverySocket);
    WSACleanup();

    return 0;

}