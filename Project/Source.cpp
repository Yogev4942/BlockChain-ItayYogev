#include <iostream>
#include <string>
#include <chrono>

#include "Wallet.h"
#include "Transaction.h"

//
//  MAIN DEMO – Wallet + Transaction (Sprint 1)
//  English documentation only
//

int main()
{
    std::cout << "=== Blockchain Demo: Wallet + Transaction ===\n\n";

    // ---------------------------------------------------------
    // 1. Create sender wallet
    // ---------------------------------------------------------
    std::cout << "[1] Creating sender wallet...\n";
    Wallet senderWallet;

    std::string senderPub = senderWallet.getPublicKey();
    std::string senderPriv = senderWallet.getPrivateKey();

    std::cout << "   Public Key:  " << senderPub << "\n";
    std::cout << "   Private Key: " << senderPriv << "\n\n";


    // ---------------------------------------------------------
    // 2. Create receiver wallet
    // ---------------------------------------------------------
    std::cout << "[2] Creating receiver wallet...\n";
    Wallet receiverWallet;


    std::string receiverPub = receiverWallet.getPublicKey();
    std::cout << "   Receiver Public Key: " << receiverPub << "\n\n";


    // ---------------------------------------------------------
    // 3. Create a transaction (signature will be added later)
    // ---------------------------------------------------------
    std::cout << "[3] Creating transaction object...\n";

    uint64_t timestamp =
        static_cast<uint64_t>(std::chrono::system_clock::now()
            .time_since_epoch().count());

    Transaction tx(
        senderPub,
        receiverPub,
        42.0,
        timestamp,
        "" // no signature yet
    );

    std::cout << "   Transaction created.\n";
    std::cout << "   Amount: 42.0\n";
    std::cout << "   Timestamp: " << timestamp << "\n\n";

    /*
    // ---------------------------------------------------------
    // 4. Serialize transaction (WITHOUT signature) for signing
    // ---------------------------------------------------------
    std::cout << "[4] Signing transaction...\n";

    // We reconstruct "unsigned" transaction manually:
    std::vector<uint8_t> unsignedData;
    SerializationUtils helper;

    helper.appendString(unsignedData, senderPub);
    helper.appendString(unsignedData, receiverPub);
    helper.appendBytes(unsignedData, tx.getAmount(), sizeof(double));
    helper.appendBytes(unsignedData, &timestamp, sizeof(uint64_t));

    std::string rawToSign(unsignedData.begin(), unsignedData.end());

    std::string signature = senderWallet.signMessage(rawToSign);

    tx.setSignature(signature);

    std::cout << "   Signature added.\n";
    std::cout << "   Signature: " << signature << "\n\n";


    // ---------------------------------------------------------
    // 5. Compute transaction ID (hash)
    // ---------------------------------------------------------
    tx.computeId();
    std::cout << "[5] Transaction ID (SHA-256):\n";
    std::cout << "   " << tx.getTransactionId() << "\n\n";


    // ---------------------------------------------------------
    // 6. Verify signature
    // ---------------------------------------------------------
    std::cout << "[6] Verifying transaction signature...\n";

    bool valid = tx.verifySignature();

    std::cout << "   Signature verification: "
        << (valid ? "VALID" : "INVALID") << "\n\n";


    // ---------------------------------------------------------
    // End
    // ---------------------------------------------------------
    std::cout << "=== Demo Completed Successfully ===\n";
*/
    return 0;

}
