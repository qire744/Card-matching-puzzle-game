#include "GameModel.h"

GameModel::GameModel()
    : _bottomCard(nullptr)
{
}

GameModel::~GameModel()
{
    // 清理所有卡牌对象
    for (auto card : _playFieldCards) {
        delete card;
    }
    for (auto card : _stackCards) {
        delete card;
    }
    if (_bottomCard) {
        delete _bottomCard;
    }
}
// 获取和设置游戏区域卡牌
void GameModel::setPlayFieldCards(const std::vector<CardModel*>& cards)
{
    _playFieldCards = cards;
    updateCardMap();
}
// 获取和设置底部卡牌（当前显示的底部卡牌）
void GameModel::setBottomCard(CardModel* card)
{
    _bottomCard = card;
    if (card) {
        _cardMap[card->getCardId()] = card;
    }
}
// 获取和设置堆栈卡牌
void GameModel::setStackCards(const std::vector<CardModel*>& cards)
{
    _stackCards = cards;
    updateCardMap();
}
// 根据ID获取卡牌
CardModel* GameModel::getCardById(int cardId) const
{
    auto it = _cardMap.find(cardId);
    if (it != _cardMap.end()) {
        return it->second;
    }
    return nullptr;
}
// 从游戏区域移除卡牌
bool GameModel::removeCardFromPlayField(int cardId)
{
    for (auto it = _playFieldCards.begin(); it != _playFieldCards.end(); ++it) {
        if ((*it)->getCardId() == cardId) {
            _playFieldCards.erase(it);
            _cardMap.erase(cardId);
            return true;
        }
    }
    return false;
}
// 从堆栈抽取顶部卡牌
CardModel* GameModel::drawCardFromStack()
{
    if (_stackCards.empty()) {
        CCLOG("GameModel: Stack is empty, cannot draw");
        return nullptr;
    }

    CardModel* topCard = _stackCards.back();
    _stackCards.pop_back();

    // 更新卡牌映射
    _cardMap.erase(topCard->getCardId());

    CCLOG("GameModel: Drew card %d from stack, remaining stack size: %d",
        topCard->getCardId(), _stackCards.size());

    return topCard;
}
// 添加卡牌到底部
void GameModel::addCardToBottom(CardModel* card)
{
    CCLOG("GameModel: Adding card %d to bottom, current bottom card: %p",
        card ? card->getCardId() : -1, _bottomCard);

    if (_bottomCard) {
        // 将当前底部卡牌移回堆栈（如果需要）
        CCLOG("GameModel: Moving current bottom card %d back to stack", _bottomCard->getCardId());
        _stackCards.insert(_stackCards.begin(), _bottomCard);
    }

    _bottomCard = card;
    if (card) {
        _cardMap[card->getCardId()] = card;
        CCLOG("GameModel: New bottom card set to %d", card->getCardId());
    }

    CCLOG("GameModel: Stack size after addToBottom: %d", _stackCards.size());
}

void GameModel::updateCardMap()
{
    _cardMap.clear();
    for (auto card : _playFieldCards) {
        _cardMap[card->getCardId()] = card;
    }
    for (auto card : _stackCards) {
        _cardMap[card->getCardId()] = card;
    }
    if (_bottomCard) {
        _cardMap[_bottomCard->getCardId()] = _bottomCard;
    }
}