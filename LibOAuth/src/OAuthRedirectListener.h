// Class Name : OAuthRedirectListener
// Description : Opens a socket on the localhost port, waits 
// for redirection, and reads callback URL to return
// code, state, and any error. Checks if the state
// matches the flow generated. Returns result to the caller
// and closes the connectio and listening socket.

#ifndef OAuthRedirectListener_h
#define OAuthRedirectListener_h

#include <cstdint>
#include <string> 

typedef struct OAuthCallbackResult
{
    std::string Code;
    std::string State;
    std::string Error;
} OAuthCallbackResult_t;

class OAuthRedirectListener
{
public:
    OAuthRedirectListener();
    ~OAuthRedirectListener();
    bool OpenSocket(uint16_t Port);
    void WaitForCallback();
private:
    void CloseSocket();
    int32_t ServerSocket;
};

#endif
