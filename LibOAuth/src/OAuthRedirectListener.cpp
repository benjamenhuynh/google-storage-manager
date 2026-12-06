#include "OAuthRedirectListener.h"

#include <arpa/inet.h>
#include <chrono>
#include <iostream>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

OAuthRedirectListener::OAuthRedirectListener()
: ServerSocket(-1)
{
}


OAuthRedirectListener::~OAuthRedirectListener()
{
}


bool OAuthRedirectListener::OpenSocket(uint16_t Port)
{
    if (ServerSocket >= 0) return false;

    ServerSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (ServerSocket < 0) return false;

    sockaddr_in Address{};
    Address.sin_family = AF_INET;
    Address.sin_port = htons(Port);
    Address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(ServerSocket, reinterpret_cast<sockaddr*>(&Address), sizeof(Address)) < 0 || listen(ServerSocket, 1) < 0)
    {
        CloseSocket();
        return false;
    }

    //maybe we do a WaitForCallback() at the end here 
    return true;
}

void OAuthRedirectListener::WaitForCallback()
{
    pollfd PollSocket;
    PollSocket.fd = ServerSocket;
    PollSocket.events = POLLIN;
    int PollResult = poll(&PollSocket, 1, 300000);
    if (PollResult > 0)
    {
        int ClientSocket = accept(ServerSocket, nullptr, nullptr);
        
        char RequestBuffer[4096];

        ssize_t BytesReceived = recv(ClientSocket, RequestBuffer, sizeof(RequestBuffer) - 1, 0 );
        if (BytesReceived > 0)
        {
            std::string Request(RequestBuffer, static_cast<std::size_t>(BytesReceived));
            std::cout << Request;
        }
    }  

    //0 is for timeout and -1 is for error occurred 
}

void OAuthRedirectListener::CloseSocket()
{
    if (ServerSocket >= 0 ) 
    {
        close(ServerSocket);
        ServerSocket = -1;
    }
}
