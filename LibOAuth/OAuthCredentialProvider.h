// Class : OAuthCredentialProvider
// Description : Reads, parses, stores credentials from the local JSON file and provides
// to classes that need it


#ifndef OAuthCredentialProvider_h
#define OAuthCredentialProvider_h

#include <string>

class OAuthCredentialProvider
{
public:
    OAuthCredentialProvider(const std::string & CredentialPath);
    ~OAuthCredentialProvider();
private:
    std::string ReadFile (const std::string & Path);
    std::string ExtractValue (const std::string & JSON, const std::string & Key);

    std::string ClientID;
    std::string ClientSecret;
};

#endif