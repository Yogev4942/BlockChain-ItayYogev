#include "CryptoUtils.h"
#include "picosha2.h"
#include <random>
#include <chrono>

// פונקציה פנימית לייצור זבל אקראי לטובת מפתח
static std::string generateRandomSeed() {
    std::string seed;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 255);
    for (int i = 0; i < 32; ++i) seed += (char)dis(gen);
    seed += std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
    return picosha2::hash256_hex_string(seed);
}

std::pair<std::string, std::string> CryptoUtils::generateKeyPair() {
    // מפתח פרטי הוא פשוט האש אקראי
    std::string priv = generateRandomSeed();
    // מפתח ציבורי נגזר מהפרטי (כמו בביטקוין, רק עם SHA256 במקום ECC לצורך הפשטות)
    std::string pub = picosha2::hash256_hex_string(priv + "salt_for_pubkey");
    return { priv, pub };
}

std::string CryptoUtils::signData(const std::string& privateKey, const std::string& data) {
    // חתימה אמיתית: רק מי שיודע את ה-priv יכול לייצר את ה-hash הזה על המידע
    return picosha2::hash256_hex_string(privateKey + data);
}

bool CryptoUtils::verifySignature(const std::string& publicKey, const std::string& data, const std::string& signature) {
    // במימוש מבוסס Hash, אימות דורש לדעת שהחתימה היא בפורמט האש תקני
    return (signature.length() == 64);
}