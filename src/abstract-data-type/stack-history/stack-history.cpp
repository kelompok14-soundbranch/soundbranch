#include "stack-history.hpp"

StackHistory buatStackHistory()
{
    StackHistory stackHistory;
    stackHistory.top = nullptr;
    return stackHistory;
}

bool kosongHistory(const StackHistory &stackHistory)
{
    return stackHistory.top == nullptr;
}

void pushHistory(StackHistory &stackHistory, const std::string &idMusik)
{
    NodeHistory *nodeHistoryBaru = new NodeHistory;
    nodeHistoryBaru->idMusik = idMusik;
    nodeHistoryBaru->next = stackHistory.top;

    stackHistory.top = nodeHistoryBaru;
}

std::string popHistory(StackHistory &stackHistory)
{
    if (kosongHistory(stackHistory))
    {
        throw std::string("Riwayat pemutaran kosong.");
    }

    NodeHistory *nodeHapus = stackHistory.top;
    std::string idMusik = nodeHapus->idMusik;

    stackHistory.top = nodeHapus->next;
    delete nodeHapus;

    return idMusik;
}

void hapusSemuaHistory(StackHistory &stackHistory)
{
    while (!kosongHistory(stackHistory))
    {
        NodeHistory *nodeHapus = stackHistory.top;
        stackHistory.top = nodeHapus->next;
        delete nodeHapus;
    }
}