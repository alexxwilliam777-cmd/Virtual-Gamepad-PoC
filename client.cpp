#include<iostream>
#include<string>
#include<WinSock2.h>
#include<ws2tcpip.h>
#include "Protocol.h"

#pragma comment (lib, "ws2_32.lib");

using namespace std;

int main(){
    WSADATA wsaDATA;
    if(WSAStartup(MAKEWORD(2, 2), &wsaDATA)!=0){
        cout << "Winsock Creation failed" << endl;
        return 1;
    }

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    char broadcastpermission = 1;
    setsockopt(clientSocket, SOL_SOCKET, SO_BROADCAST, &broadcastpermission, sizeof(broadcastpermission));

    sockaddr_in broadcastAddr;
    broadcastAddr.sin_family = AF_INET;
    broadcastAddr.sin_addr.s_addr = htonl(INADDR_BROADCAST);

    const char* shout = "Discovered Server";

    for(int port = 50000; port <= 50020; port++){
        broadcastAddr.sin_port = htons(port);
        sendto(clientSocket, shout, (int)strlen(shout), 0, (sockaddr*)&broadcastAddr, sizeof(broadcastAddr));
    }

    sockaddr_in serverAddr;
    int serverAddrSize = sizeof(serverAddr);
    char buffer[1024] = {0};

    recvfrom(clientSocket, buffer, sizeof(buffer), 0, (sockaddr*)&serverAddr, &serverAddrSize);

    int targetInputPort = stoi(buffer);

    char serverIpText[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &serverAddr.sin_addr, serverIpText, INET_ADDRSTRLEN);

    sockaddr_in targetAddr;
    targetAddr.sin_family = AF_INET;
    targetAddr.sin_port = htons(targetInputPort);
    targetAddr.sin_addr = serverAddr.sin_addr;

    cout << "Client Ready" << endl;
 
    ControllerState mystate = {0};

    while(true){
        mystate.buttons = BTN_DPAD_RIGHT | BTN_Y;

        sendto(clientSocket, (char*)&mystate, sizeof(ControllerState), 0, (sockaddr*)&targetAddr, sizeof(targetAddr));

        cout << "D-PAD RIGHT + Y" << endl;
        Sleep(50); 

    
        mystate.buttons = 0; 
        sendto(clientSocket, (char*)&mystate, sizeof(ControllerState), 0, (sockaddr*)&targetAddr, sizeof(targetAddr));
        
        cout << "Buttons released" << endl;
        Sleep(1000); 
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;

}

