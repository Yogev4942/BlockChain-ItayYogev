#include "Mempool.h"

bool Mempool::addTransaction(const Transaction& tx)
{
	std::size_t size_st = this->m_transactions.size();
	double size_d = static_cast<double>(size_st);

	// Cast the size to a double
	std::string idtx = std::to_string(size_d);
	std::pair<const std::string, Transaction> newTx({ idtx, tx });

	this->m_transactions.insert({ idtx, tx });

}

bool Mempool::addTransaction(const Transaction& tx)
{
	// המרה למחרוזת (עדיף להשתמש ב-size_t ישירות ללא double)
	std::string idtx = std::to_string(this->m_transactions.size());

	// שימוש ב-emplace במקום ב-insert + make_pair
	auto result = this->m_transactions.emplace(idtx, tx);

	// חובה להחזיר ערך! result.second אומר אם ההוספה הצליחה
	return result.second;
}