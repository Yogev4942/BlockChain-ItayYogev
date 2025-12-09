#include "Storage.h"
#include "sqlite3.h"
#include <iostream>

Storage::Storage(const std::string& dbPath) : m_path(dbPath), m_db(nullptr) {
    if (sqlite3_open(dbPath.c_str(), (sqlite3**)&m_db) != SQLITE_OK) {
        std::cerr << "Cannot open DB\n";
    }
}
Storage::~Storage() { if (m_db) sqlite3_close((sqlite3*)m_db); }

bool Storage::init() {
    const char* sql =
        // 1. Wallets Table (Original, Corrected)
        "CREATE TABLE IF NOT EXISTS wallets ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "name TEXT UNIQUE, "
        "pubkey_base64 TEXT, "
        "enc_priv_b64 TEXT, "
        "salt_b64 TEXT, "
        "iv_b64 TEXT"
        "); " 
        // 2. Transactions Table (Required for Storage::saveTransaction)
        "CREATE TABLE IF NOT EXISTS transactions("
            "id INTEGER PRIMARY KEY AUTOINCREMENT,"
            "senderPubKey   TEXT    NOT NULL,"
            "receiverPubKey TEXT    NOT NULL,"
            "amount         REAL    NOT NULL,"
            "signature      TEXT    NOT NULL,"
            "timestamp      INTEGER NOT NULL,"
            "transactionId  TEXT    UNIQUE NOT NULL"
        ");"
        // 3. Blocks Table (Required for Storage::saveBlock)
        "CREATE TABLE IF NOT EXISTS blocks ("
        "hash TEXT PRIMARY KEY, " // Hash serves as the primary key
        "prevHash TEXT, "
        "timestamp INTEGER, "
        "nonce INTEGER, "
        "difficulty INTEGER, "
        "data TEXT" 
        ");";

    char* err = nullptr;
    if (sqlite3_exec((sqlite3*)m_db, sql, nullptr, nullptr, &err) != SQLITE_OK) {
        std::cerr << "Init failed: " << err << "\n";
        sqlite3_free(err);
        return false;
    }
    return true;
}

bool Storage::saveWallet(const std::string& name,
    const std::string& pubkey_base64,
    const std::string& enc_priv_b64,
    const std::string& salt_b64,
    const std::string& iv_b64,
    int& outId) {
    const char* sql = "INSERT INTO wallets (name,pubkey_base64,enc_priv_b64,salt_b64,iv_b64) VALUES (?,?,?,?,?) ON CONFLICT(name) DO UPDATE SET pubkey_base64=excluded.pubkey_base64, enc_priv_b64=excluded.enc_priv_b64, salt_b64=excluded.salt_b64, iv_b64=excluded.iv_b64;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2((sqlite3*)m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, pubkey_base64.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, enc_priv_b64.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 4, salt_b64.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 5, iv_b64.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) { sqlite3_finalize(stmt); return false; }
    sqlite3_finalize(stmt);
    outId = (int)sqlite3_last_insert_rowid((sqlite3*)m_db);
    return true;
}

bool Storage::saveTransaction(const Transaction& tx)
{
    const char* sql =
        "INSERT INTO transactions (senderPubKey, receiverPubKey, amount, signature, timestamp, transactionId) "
        "VALUES (?, ?, ?, ?, ?, ?);";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2((sqlite3*)m_db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "SaveTransaction: Prepare failed: "
            << sqlite3_errmsg((sqlite3*)m_db) << "\n";
        return false;
    }

    sqlite3_bind_text(stmt, 1, tx.getSender().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, tx.getReciever().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 3, tx.getAmount());
    sqlite3_bind_text(stmt, 4, tx.getSignature().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 5, (sqlite3_int64)tx.getTimestamp());
    sqlite3_bind_text(stmt, 6, tx.getId().c_str(), -1, SQLITE_TRANSIENT);

    bool ok = sqlite3_step(stmt) == SQLITE_DONE;

    sqlite3_finalize(stmt);
    return ok;
}


bool Storage::saveBlock(const Block& block)
{
    std::string q =
        "INSERT OR REPLACE INTO blocks (hash, prevHash, timestamp, nonce, difficulty, data) "
        "VALUES (?,?,?,?,?,?);";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2((sqlite3*)m_db, q.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    std::vector<uint8_t> serialized_data = block.serializeData();

    // Bind non-BLOB fields (assuming these still return std::string)
    sqlite3_bind_text(stmt, 1, block.getHash().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, block.getPrevHash().c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, block.getTimestamp());
    sqlite3_bind_int(stmt, 4, block.getNonce());
    sqlite3_bind_int(stmt, 5, block.getDifficulty());
    sqlite3_bind_blob(
        stmt,
        6,                                          
        serialized_data.data(),                     
        (int)serialized_data.size(),                
        SQLITE_TRANSIENT                            
    );

    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);

    return ok;
}

bool Storage::loadWalletByName(const std::string& name, StoredWallet& out) {
    const char* sql = "SELECT id,name,pubkey_base64,enc_priv_b64,salt_b64,iv_b64 FROM wallets WHERE name=? LIMIT 1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2((sqlite3*)m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    bool found = false;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        out.id = sqlite3_column_int(stmt, 0);
        out.name = (const char*)sqlite3_column_text(stmt, 1);
        out.pubkey_base64 = (const char*)sqlite3_column_text(stmt, 2);
        out.enc_priv_b64 = (const char*)sqlite3_column_text(stmt, 3);
        out.salt_b64 = (const char*)sqlite3_column_text(stmt, 4);
        out.iv_b64 = (const char*)sqlite3_column_text(stmt, 5);
        found = true;
    }
    sqlite3_finalize(stmt);
    return found;
}

bool Storage::loadBlock(const std::string& hash, Block& outBlock)
{
    const char* sql =
        "SELECT hash, prevHash, timestamp, nonce, difficulty, data "
        "FROM blocks WHERE hash=? LIMIT 1;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2((sqlite3*)m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) {
        std::cerr << "Load Block Prepare failed: "
            << sqlite3_errmsg((sqlite3*)m_db) << "\n";
        return false;
    }

    // bind input hash
    sqlite3_bind_text(stmt, 1, hash.c_str(), -1, SQLITE_TRANSIENT);

    bool found = false;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        found = true;

        // Read DB fields
        std::string loadedHash = (const char*)sqlite3_column_text(stmt, 0);
        std::string prevHash = (const char*)sqlite3_column_text(stmt, 1);
        uint64_t timestamp = sqlite3_column_int64(stmt, 2);
        uint32_t nonce = sqlite3_column_int(stmt, 3);
        unsigned int difficulty = sqlite3_column_int(stmt, 4);

        // Read BLOB
        const uint8_t* blob_data = (const uint8_t*)sqlite3_column_blob(stmt, 5);
        int blob_size = sqlite3_column_bytes(stmt, 5);

        std::vector<uint8_t> bin(blob_data, blob_data + blob_size);

        // Deserialize the block
        Block b = Block::deserialize(bin);

        *(std::string*)&b = loadedHash; 

        outBlock = b;
    }

    sqlite3_finalize(stmt);
    return found;
}

bool Storage::loadTransaction(const std::string& txId, Transaction& outTx)
{
    const char* sql =
        "SELECT senderPubKey, receiverPubKey, amount, signature, timestamp, transactionId "
        "FROM transactions WHERE transactionId = ? LIMIT 1;";

    sqlite3_stmt* stmt = nullptr;

    if (sqlite3_prepare_v2((sqlite3*)m_db, sql, -1, &stmt, nullptr) != SQLITE_OK)
    {
        std::cerr << "LoadTransaction: Prepare failed: "
            << sqlite3_errmsg((sqlite3*)m_db) << "\n";
        return false;
    }

    sqlite3_bind_text(stmt, 1, txId.c_str(), -1, SQLITE_TRANSIENT);

    bool found = false;

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        std::string sender = (const char*)sqlite3_column_text(stmt, 0);
        std::string receiver = (const char*)sqlite3_column_text(stmt, 1);
        double amount = sqlite3_column_double(stmt, 2);
        std::string signature = (const char*)sqlite3_column_text(stmt, 3);
        uint64_t timestamp = (uint64_t)sqlite3_column_int64(stmt, 4);
        std::string id = (const char*)sqlite3_column_text(stmt, 5);

        // Reconstruct Transaction
        outTx = Transaction(sender, receiver, amount, timestamp, signature);
        outTx.computeId();          // recalc local hash
        outTx._transactionId = id;  // restore original ID (requires friend)

        found = true;
    }

    sqlite3_finalize(stmt);
    return found;
}



std::vector<StoredWallet> Storage::listWallets() {
    std::vector<StoredWallet> out;
    const char* sql = "SELECT id,name,pubkey_base64,enc_priv_b64,salt_b64,iv_b64 FROM wallets;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2((sqlite3*)m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) return out;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        StoredWallet w;
        w.id = sqlite3_column_int(stmt, 0);
        w.name = (const char*)sqlite3_column_text(stmt, 1);
        w.pubkey_base64 = (const char*)sqlite3_column_text(stmt, 2);
        w.enc_priv_b64 = (const char*)sqlite3_column_text(stmt, 3);
        w.salt_b64 = (const char*)sqlite3_column_text(stmt, 4);
        w.iv_b64 = (const char*)sqlite3_column_text(stmt, 5);
        out.push_back(w);
    }
    sqlite3_finalize(stmt);
    return out;
}

bool Storage::removeWallet(const std::string& name) {
    const char* sql = "DELETE FROM wallets WHERE name=?;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2((sqlite3*)m_db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, name.c_str(), -1, SQLITE_TRANSIENT);
    bool ok = (sqlite3_step(stmt) == SQLITE_DONE);
    sqlite3_finalize(stmt);
    return ok;
}
