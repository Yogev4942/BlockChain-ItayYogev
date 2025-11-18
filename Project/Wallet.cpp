#include "Wallet.h"
#include "ec.h" 
#include <string>
#include <sstream>
#include <iomanip>

std::string generatePrivateKey() {
    uint8_t priv[32];
    ec_make_privkey(priv);
    stringstream ss;
    for (int i = 0; i < 32; i++)
        ss << hex << setw(2) << setfill('0') << (int)priv[i];
    return ss.str(); // HEX string
}

std::string generatePublicKey(const std::string& privKeyHex) {
    uint8_t priv[32];
    uint8_t pub[64];
    for (int i = 0; i < 32; i++)
        priv[i] = stoi(privKeyHex.substr(i * 2, 2), 0, 16);

    ec_make_pubkey(pub, priv);
    stringstream ss;
    for (int i = 0; i < 64; i++)
        ss << hex << setw(2) << setfill('0') << (int)pub[i];
    return ss.str();
}

Wallet::Wallet(std::string passphrase) : _isUnlocked(0)
{
    _privateKey = generatePrivateKey(); // ECC
    _publicKey = generatePublicKey(_privateKey);
    std::string encryptedPriv = AES_Encrypt(_privateKey, passphrase);
    bool success = saveToFile(encryptedPriv, _publicKey, "keystore.json");
    if (success == 0) {
        exit(-1); // ##to change
    }

}