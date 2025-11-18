#include <iostream>
#include "Wallet.h"

int main() {
    Wallet w;

    std::cout << "Public Key: " << w.getPublicKey() << "\n";
    std::cout << "Address:    " << w.getAddress() << "\n";
    std::cout << "PrivateKey: " << w.getPrivateKey() << "\n\n";

    std::string msg = "Hello Blockchain!";
    std::string sig = w.signMessage(msg);

    std::cout << "Signature: " << sig << "\n";
    std::cout << "Verify:    " << (w.verifyMessage(msg, sig) ? "OK" : "FAIL") << "\n";

    return 0;
}