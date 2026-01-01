#include "Mempool.h"
#include <algorithm>

bool Mempool::addTransaction(const fulltx& fulltx)
{
	std::size_t old_size = this->m_transactions.size();
	std::string idtx = std::to_string(old_size);

	this->m_transactions.emplace(idtx, fulltx);

	return this->m_transactions.size() > old_size;
}


bool Mempool::hasTransaction(const std::string& txId) const
{
	return this->m_transactions.find(txId) != m_transactions.end();
}

void Mempool::removeTransaction(const std::string& txId)
{
	m_transactions.erase(txId);
}

bool Mempool::getTransaction(const std::string& txId, Transaction& outTx) const
{
	bool exists = false;
	auto it = this->m_transactions.find(txId);

	if (it != this->m_transactions.end()) {
		fulltx foundFullTx = it->second;
		outTx = foundFullTx.tx;
		exists = true;
	}
	return exists;
}

std::vector<Transaction> Mempool::getAllTransactions() const
{
	std::vector<Transaction> allTx;
	allTx.reserve(this->m_transactions.size());
	for (auto const& pair : this->m_transactions)
	{
		allTx.push_back(pair.second.tx);
	}
	return allTx;
}

std::vector<fulltx> Mempool::getTransactionsByFee(size_t minFee = 0) const
{
	std::vector<fulltx> vectorTransactionsByFee;
	for (const auto& val : m_transactions)
	{
		if (val.second.fee > minFee)
		{
			vectorTransactionsByFee.push_back(val.second);
		}
	}
	std::sort(vectorTransactionsByFee.begin(), vectorTransactionsByFee.end(), [](const fulltx& a, const fulltx& b)
		{
			return a.fee > b.fee;
		});
	return vectorTransactionsByFee;
}

void Mempool::clear()
{
	this->m_transactions.clear();
}

size_t Mempool::size() const
{
	return m_transactions.size();
}
