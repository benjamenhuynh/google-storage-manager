#include "OAuthCredentialProvider.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

OAuthCredentialProvider::OAuthCredentialProvider(const std::string & CredentialPath)
{
    std::string CredentialJSON = ReadFile(CredentialPath);

    ClientID = ExtractValue(CredentialJSON, "client_id");
    ClientSecret = ExtractValue(CredentialJSON, "client_secret");
}


OAuthCredentialProvider::~OAuthCredentialProvider()
{

}


std::string OAuthCredentialProvider::ReadFile(const std::string & Path)
{
    std::ostringstream JSONString;
    std::ifstream file(Path);
    if (!file)
    {
        throw std::runtime_error("Cannot open " + Path);
    }

    JSONString << file.rdbuf();
    return JSONString.str();
}


std::string OAuthCredentialProvider::ExtractValue(const std::string & JSON, const std::string & Key)
{
    std::string Value;
    const std::string Needle = "\"" + Key + "\"";
    auto Pos = JSON.find(Needle);

    if (std::string::npos != Pos)
    {
        std::string TempValue = JSON.substr(Pos, JSON.size() - Pos);
        auto StartPos = TempValue.find(":\"") + 2; //the only case this won't work is for redirect_uris
        auto EndPos = TempValue.find('"', StartPos);
        auto ValueLength = EndPos - StartPos;
        Value = TempValue.substr(StartPos, ValueLength);
    }

    return Value; 
}
