#include "GameUtils.h"

USING_NS_CC;

static int s_cardIdCounter = 1;

int GameUtils::generateCardId()
{
    return s_cardIdCounter++;
}

bool GameUtils::isCardsMatch(int cardValue1, int cardValue2)
{
    // 处理A（1）和K（13）的特殊相邻情况
    if ((cardValue1 == 1 && cardValue2 == 13) || (cardValue1 == 13 && cardValue2 == 1)) {
        return true;
    }
    else return abs(cardValue1 - cardValue2) == 1;//相差1即可消除

}

int GameUtils::getRandomInt(int min, int max)
{
    return random(min, max);
}