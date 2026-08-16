**Virtual Gamepad Controller (C++ Proof of Concept)**

This program is a concept that is meant to demonstrate a UDP based pipeline that transmits the "simulated" gamepad controller inputs from a client to a server where both are running locally.

The goal was to understand the low level networking and input emulation, not building the commercial app. However this code can be used as a foundation for same.

**How it works?**

1. In short, the client broadcasts from port 50000 to 50020, the server catches it and replies back to client with its own port address, stabilising a UDP based pipeline between client and server.

2. We start by running the server first, by running vigembus library, which allows to allocate a virtual xbox controller. You can get [vigembus from here.](https://github.com/nefarius/ViGEmBus/releases) Then the server initialises winsock 2, then we create a socket that uses UDP protocol.

3. For allocating the port for this server socket, I used "htons(0)" instead of hardcoding of something like "htons(8080)", to let the OS secure a port by itself. It turns out to be a safe practice just in case port 8080 was already being used somewhere.

4. Then we created another socket, "discovery socket" especially for receiving the broadcast from client from port range 50000 to 50020.

5. On client side, we begin listening for the broadcast ranging from port 50000 to 50020, so when the server catches the broadcast, it also receives, client address and thus replies by sending its address, which is the port the OS secured for server, directly to client on the same address it just received. This estabilises a connection between client and server.

6. There is also this header file, "Protocol.h" that defines the controller input, as vigembus is only running on server side and client has no idea what "XUSB_GAMEPAD_A" means.

7. So for a input pressed, the client sends the state of controller to the server, the server updates the current state, same is done for input released.