#include "binance_client.h"

#include <windows.h>
#include <bcrypt.h>
#include <winhttp.h>
#include <iostream>
#include <sstream>
#include <chrono>
#include <vector>
#include <cstring>
#include <iomanip>
#include <algorithm>

#pragma comment(lib, "winhttp.lib")

static const std::string API_KEY    = "YOUR_API_KEY";
static const std::string SECRET_KEY = "YOUR_SECRET_KEY";

static const std::string HOST = "testnet.binance.vision";

// 🔥 timestamp
std::string get_timestamp()
{
    auto now = std::chrono::system_clock::now();
    auto ms  = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()).count();

    return std::to_string(ms);
}

// 🔥 TEMP signature (next step we fix real one)
std::string sign(const std::string& query)
{
    BCRYPT_ALG_HANDLE hAlg = NULL;
    BCRYPT_HASH_HANDLE hHash = NULL;

    DWORD hashObjectSize = 0;
    DWORD dataSize = 0;

    // Open algorithm provider
    if (BCryptOpenAlgorithmProvider(
            &hAlg,
            BCRYPT_SHA256_ALGORITHM,
            NULL,
            BCRYPT_ALG_HANDLE_HMAC_FLAG) != 0)
    {
        std::cout << "BCryptOpenAlgorithmProvider failed\n";
        return "";
    }

    // Get hash object size
    BCryptGetProperty(
        hAlg,
        BCRYPT_OBJECT_LENGTH,
        (PUCHAR)&hashObjectSize,
        sizeof(DWORD),
        &dataSize,
        0
    );

    std::vector<BYTE> hashObject(hashObjectSize);
    std::vector<BYTE> hash(32);

    // Create hash
    if (BCryptCreateHash(
            hAlg,
            &hHash,
            hashObject.data(),
            hashObjectSize,
            (PUCHAR)SECRET_KEY.c_str(),
            SECRET_KEY.size(),
            0) != 0)
    {
        std::cout << "BCryptCreateHash failed\n";
        return "";
    }

    // Hash data
    if (BCryptHashData(
            hHash,
            (PUCHAR)query.c_str(),
            query.size(),
            0) != 0)
    {
        std::cout << "BCryptHashData failed\n";
        return "";
    }

    // Finalize
    if (BCryptFinishHash(
            hHash,
            hash.data(),
            hash.size(),
            0) != 0)
    {
        std::cout << "BCryptFinishHash failed\n";
        return "";
    }

    // Convert to hex
    std::stringstream ss;
    for (BYTE b : hash)
    {
        ss << std::hex << std::setw(2)
           << std::setfill('0') << (int)b;
    }

    BCryptDestroyHash(hHash);
    BCryptCloseAlgorithmProvider(hAlg, 0);

    return ss.str();
}

void BinanceClient::place_order(
    const std::string& symbol,
    const std::string& side,
    double quantity,
    double price)
{
    std::stringstream query;

    query << "symbol=" << symbol
          << "&side=" << side
          << "&type=LIMIT"
          << "&timeInForce=GTC"
          << "&quantity=" << quantity
          << "&price=" << price
          << "&timestamp=" << get_timestamp();

    std::string query_str = query.str();
    std::string signature = sign(query_str);

    std::string full_query = query_str + "&signature=" + signature;

    std::wstring w_host(HOST.begin(), HOST.end());
    std::wstring w_path =
        L"/api/v3/order?" +
        std::wstring(full_query.begin(), full_query.end());

    HINTERNET hSession = WinHttpOpen(
        L"HFT Bot",
        WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
        WINHTTP_NO_PROXY_NAME,
        WINHTTP_NO_PROXY_BYPASS,
        0
    );

    HINTERNET hConnect = WinHttpConnect(
        hSession,
        w_host.c_str(),
        INTERNET_DEFAULT_HTTPS_PORT,
        0
    );

    HINTERNET hRequest = WinHttpOpenRequest(
        hConnect,
        L"POST",
        w_path.c_str(),
        NULL,
        WINHTTP_NO_REFERER,
        WINHTTP_DEFAULT_ACCEPT_TYPES,
        WINHTTP_FLAG_SECURE
    );

    std::wstring header = L"X-MBX-APIKEY: " +
        std::wstring(API_KEY.begin(), API_KEY.end());

    WinHttpAddRequestHeaders(
        hRequest,
        header.c_str(),
        -1L,
        WINHTTP_ADDREQ_FLAG_ADD
    );

    BOOL result = WinHttpSendRequest(
        hRequest,
        WINHTTP_NO_ADDITIONAL_HEADERS,
        0,
        WINHTTP_NO_REQUEST_DATA,
        0,
        0,
        0
    );

    if (result)
    {
        WinHttpReceiveResponse(hRequest, NULL);

        // 🔥 Read response (VERY IMPORTANT)
        DWORD size = 0;
        WinHttpQueryDataAvailable(hRequest, &size);

        if (size > 0)
        {
            std::string response(size, 0);
            DWORD downloaded = 0;

            WinHttpReadData(
                hRequest,
                &response[0],
                size,
                &downloaded
            );

            std::cout << "BINANCE RESPONSE: "
                      << response
                      << std::endl;
        }
    }
    else
    {
        std::cout << "HTTP REQUEST FAILED\n";
    }

    WinHttpCloseHandle(hRequest);
    WinHttpCloseHandle(hConnect);
    WinHttpCloseHandle(hSession);
}