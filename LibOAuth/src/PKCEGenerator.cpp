#include "PKCEGenerator.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <CommonCrypto/CommonDigest.h> // Common Crypto only works for MacOS to remove later
#include <CommonCrypto/CommonRandom.h>

PKCEGenerator::PKCEGenerator()
{
}


PKCEGenerator::~PKCEGenerator()
{
}


std::pair<std::string, std::string> PKCEGenerator::GeneratePKCE()
{
    std::pair<std::string, std::string> PKCEPair;
    std::array<unsigned char, CC_SHA256_DIGEST_LENGTH> VerifierBytes;

    CCRandomGenerateBytes(VerifierBytes.data(), VerifierBytes.size());
    std::string VerifierString = Base64UrlEncode(VerifierBytes.data(), VerifierBytes.size());

    std::array<unsigned char, CC_SHA256_DIGEST_LENGTH> VerifierSHA256Bytes;

    CC_SHA256(VerifierString.data(), static_cast<CC_LONG>(VerifierString.size()), VerifierSHA256Bytes.data());
    std::string ChallengeString = Base64UrlEncode(VerifierSHA256Bytes.data(), VerifierSHA256Bytes.size());

    PKCEPair = {VerifierString, ChallengeString};
    return PKCEPair;
}


std::string PKCEGenerator::Base64UrlEncode(const unsigned char * Data, size_t Length)
{
    const char BaseAlphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

    std::string Result;
    Result.reserve((Length * 4 + 2) / 3);

    for (size_t Idx = 0; Idx < Length; Idx += 3)
    {
        const uint32_t Byte0 = Data[Idx];
        const uint32_t Byte1 = Idx + 1 < Length ? Data[Idx + 1] : 0;
        const uint32_t Byte2 = Idx + 2 < Length ? Data[Idx + 2] : 0;
        const uint32_t PackedBytes = (Byte0 << 16) | (Byte1 << 8) | Byte2;

        Result += BaseAlphabet[(PackedBytes >> 18) & 0x3F];
        Result += BaseAlphabet[(PackedBytes >> 12) & 0x3F];

        if (Idx + 1 < Length)
            Result += BaseAlphabet[(PackedBytes >> 6) & 0x3F];

        if (Idx + 2 < Length)
            Result += BaseAlphabet[PackedBytes & 0x3F];
    }

    return Result;
}
