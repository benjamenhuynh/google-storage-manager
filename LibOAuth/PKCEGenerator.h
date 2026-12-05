//Class Name :  PKCE (Proof Key For Code Exchange)
// Description : PKCE (pronounce pixie) takes in Verifier Generation 
// requests turns into a Code Challenge for OAuth Requests
//Todo: I want the generated pair to keep track of how long the pair was used since generation so we can 
//create a new pair

#ifndef PKCEGenerator_h
#define PKCEGenerator_h

#include <string> 
#include <utility>

class PKCEGenerator
{
public:
    PKCEGenerator();
    ~PKCEGenerator();

    std::pair<std::string, std::string> GeneratePKCE();
private:
    std::string Base64UrlEncode(const unsigned char * Data, std::size_t Length);
};

#endif
