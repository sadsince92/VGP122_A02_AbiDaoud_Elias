#include "pch.h"
#include "LevelScene.h"

LevelScene::LevelScene(std::string id, Camera* c, World* w) : Scene(id, c, w)
{
    betTotal = 0;

    deck = new Deck();

    bg = new Image("bg", "images/bg.png", 0.0f, 0.0f);
    chipbg = new Image("chipbg", "images/chipbg.png", 1025.0f, 0.0f);
    table = new Image("table", "images/table.png", 0.0f, 0.0f);

    dealerLabel = new Text("dealerLabel", "fonts/ds-digit.ttf", "DEALER", 5.0f, 10.0f, 70, { 255, 255, 0, 255 });
    playerLabel = new Text("playerLabel", "fonts/ds-digit.ttf", "PLAYER", 5.0f, 250.0f, 70, { 255, 255, 0, 255 });
    dealerLabel->setVisible(false);
    playerLabel->setVisible(false);

    wallet = new Wallet("wallet", 425.0f, 10.0f, 1000);
    bank = new Bank("chip", "images/CHIPS.png", 1050.0f, 20.0f, 2, 5, wallet);
    bank->setWallet(wallet);
    bank->setActive(false);
    wallet->setVisible(false);

    playBtn = new Button("play", "images/buttons.png", 50.0f, 680.0f, 1, 7);
    betBtn = new Button("bet", "images/buttons.png", 50.0f, 680.0f, 1, 7);
    hitBtn = new Button("hit", "images/buttons.png", 200.0f, 680.0f, 1, 7);
    standBtn = new Button("stand", "images/buttons.png", 350.0f, 680.0f, 1, 7);
    ddownBtn = new Button("ddown", "images/buttons.png", 500.0f, 680.0f, 1, 7);
    splitBtn = new Button("split", "images/buttons.png", 650.0f, 680.0f, 1, 7);
    quitBtn = new Button("quit", "images/buttons.png", 800.0f, 680.0f, 1, 7);

    playBtn->addFrame("play", 0, 134, 48, 1, 7);
    betBtn->addFrame("bet", 4, 134, 48, 1, 7);
    hitBtn->addFrame("hit", 2, 134, 48, 1, 7);
    standBtn->addFrame("stand", 3, 134, 48, 1, 7);
    ddownBtn->addFrame("ddown", 5, 134, 48, 1, 7);
    splitBtn->addFrame("split", 6, 134, 48, 1, 7);
    quitBtn->addFrame("quit", 1, 134, 48, 1, 7);
}

void LevelScene::onEnter()
{
    addGameObject(bg, 0);
    addGameObject(chipbg, 0);
    addGameObject(table, 1);
    addGameObject(playBtn, 2);
    addGameObject(betBtn, 2);
    addGameObject(hitBtn, 2);
    addGameObject(standBtn, 2);
    addGameObject(ddownBtn, 2);
    addGameObject(splitBtn, 2);
    addGameObject(quitBtn, 2);
    addGameObject(dealerLabel, 2);
    addGameObject(playerLabel, 2);
    addGameObject(bank, 2);
    addGameObject(wallet, 2);

    addEventListener(KeyboardEvent::KEYDOWN, this, &LevelScene::onKeyDown);
    addEventListener(Button::PRESSED, this, &LevelScene::onButtonPressed);

    displayButtons(true, false, false, false, false, false);
    dealerLabel->setText("Welcome to Blackjack!");
    dealerLabel->setVisible(true);

    playerLabel->setText("Press PLAY to begin");
    playerLabel->setVisible(true);
}

void LevelScene::onExit()
{
    removeEventListener(KeyboardEvent::KEYDOWN, this, &LevelScene::onKeyDown);
    removeEventListener(Button::PRESSED, this, &LevelScene::onButtonPressed);

    delete deck;
}

void LevelScene::update(float delta)
{
    Scene::update(delta);
}

void LevelScene::render() 
{
    Scene::render();
}

void LevelScene::onKeyDown(const KeyboardEvent& e)
{
    if (e.key.code == Key::Code::Q)
    {
        Game::stop();
    }
    else if (e.key.code == Key::Code::P)
    {
        surrender();
    }
}

void LevelScene::onButtonPressed(const UserEvent& e)
{
    std::string* buttonType = static_cast<std::string*>(e.getData1());

    if (*buttonType == "play" && playBtn->isVisible())
    {
        LOG_INFO("PLAY Pressed");
        play();
    }
    else if(*buttonType == "bet" && betBtn->isVisible())
    { 
        LOG_INFO("BET Pressed");
        bet();
    }
    else if (*buttonType == "hit" && hitBtn->isVisible())
    {
        LOG_INFO("HIT Pressed");
        hit();
    }
    else if (*buttonType == "stand" && standBtn->isVisible())
    {
        LOG_INFO("STAND Pressed");
        stand();
    }
    else if (*buttonType == "ddown" && ddownBtn->isVisible())
    {
        LOG_INFO("DOUBLE DOWN Pressed");
        doubleDown();
    }
    else if (*buttonType == "split" && splitBtn->isVisible())
    {
        LOG_INFO("SPLIT Pressed");
        split();
    }
    else if (*buttonType == "quit" && quitBtn->isVisible())
    {
        LOG_INFO("QUIT Pressed");
        Game::stop();
    }
}

void LevelScene::displayButtons(bool p, bool b, bool h, bool s, bool d, bool sp)
{
    playBtn->setVisible(p);
    betBtn->setVisible(b);
    hitBtn->setVisible(h);
    standBtn->setVisible(s);
    ddownBtn->setVisible(d);
    splitBtn->setVisible(sp);
}

void LevelScene::startGame()
{
    betTotal = 0;
    currentHand = 0;

    for (auto card : dealerHand.getCards())
    {
        card->setVisible(false);
        removeGameObject(card);
    }

    for (auto hand : playerHands)
    {
        for (auto card : hand.getCards())
        {
            card->setVisible(false);
            removeGameObject(card);
        }

        hand.clear();
    }

    dealerHand.clear();
    playerHands.clear();

    dealerLabel->setText("DEALER");
    playerLabel->setText("PLAYER");
    dealerLabel->setVisible(true);
    playerLabel->setVisible(true);

    wallet->setVisible(true);
    bank->reset();
    bank->setActive(true);

    displayButtons(false, true, false, false, false, false);

    deck->shuffle();
}

void LevelScene::startRound()
{
    Hand playerHand;

    Card* card = deck->dealCard();
    card->setPosition(10.0f, 320.0f);
    addGameObject(card, 3);
    playerHand.addCard(card);

    card = deck->dealCard();
    card->setPosition(10.0f, 80.0f);
    addGameObject(card, 3);
    dealerHand.addCard(card);

    card = deck->dealCard();
    card->setPosition(160.0f, 320.0f);
    addGameObject(card, 3);
    playerHand.addCard(card);

    card = deck->dealCard();
    card->setPosition(160.0f, 80.0f);
    addGameObject(card, 3);
    dealerHand.addCard(card);

    playerHands.push_back(playerHand);
}

void LevelScene::play()
{
    startGame();
}

void LevelScene::bet()
{

    if (bank->getTotal() <= 0)
    {
        return;
    }

    if (bank->getTotal() % 2 != 0)
    {
        return;
    }

    bank->setActive(false);
    betTotal = bank->getTotal();

    startRound();
    int playerTotal = playerHands[currentHand].getValue();

    playerLabel->setText("PLAYER: " + std::to_string(playerTotal));
    for (auto card : playerHands[currentHand].getCards())
    {
        card->setFrame(card->getObjectID());
    }

    dealerHand.getCards()[0]->setFrame(
        dealerHand.getCards()[0]->getObjectID());

    if (playerHands[currentHand].getValue() == 21 ||
        dealerHand.getValue() == 21)
    {
        for (auto card : dealerHand.getCards())
        {
            card->setFrame(card->getObjectID());
        }

        dealerLabel->setText("DEALER: " +
            std::to_string(dealerHand.getValue()));

        roundResult();
        return;
    }

    playerLabel->setText("PLAYER: " +
        std::to_string(playerHands[currentHand].getValue()) +
        " (P: PASS)");
    bool canDouble = wallet->getTotal() >= betTotal;

    bool canSplit = playerHands[currentHand].canSplit() &&
        wallet->getTotal() >= betTotal;

    displayButtons(false, false, true, true, canDouble, canSplit);
}

void LevelScene::hit()
{
    drawCard();

    int playerTotal = playerHands[currentHand].getValue();

    if (playerHands.size() == 2)
    {
        playerLabel->setText("HAND " +
            std::to_string(currentHand + 1) + ": " +
            std::to_string(playerTotal));
    }
    else
    {
        playerLabel->setText("PLAYER: " +
            std::to_string(playerTotal));
    }

    if (playerTotal > 21)
    {
        if (playerHands.size() == 2)
        {
            stand();
        }
        else
        {
            roundResult();
        }
    }
    else if (playerTotal == 21)
    {
        stand();
    }
    else
    {
        displayButtons(false, false, true, true, false, false);
    }
}

void LevelScene::doubleDown()
{
    // Check if the player has exactly two cards
    if (playerHands[currentHand].getCards().size() != 2)
    {
        return;
    }

    // Check if the player can afford to double down
    if (wallet->getTotal() < betTotal)
    {
        return;
    }

  
    wallet->setTotal(wallet->getTotal() - betTotal);

   
    betTotal *= 2;
    bank->setTotal(betTotal);

   
    drawCard();

    int playerTotal = playerHands[currentHand].getValue();

    playerLabel->setText("PLAYER: " + std::to_string(playerTotal));

    if (playerTotal > 21)
    {
        roundResult();
    }
    else
    {
        stand();
    }
}

void LevelScene::stand()
{
    if (playerHands.size() == 2 && currentHand == 0)
    {
        currentHand = 1;

        playerLabel->setText("HAND 2: " +
            std::to_string(playerHands[1].getValue()));

        displayButtons(false, false, true, true, false, false);

        return;
    }

    dealDealer();
    roundResult();
}

void LevelScene::split()
{
    if (playerHands.size() != 1)
    {
        return;
    }

    if (!playerHands[currentHand].canSplit())
    {
        return;
    }

    if (wallet->getTotal() < betTotal)
    {
        return;
    }

    // Deduct the second bet
    wallet->setTotal(wallet->getTotal() - betTotal);

    // Separate the original cards
    Card* firstCard = playerHands[0].getCards()[0];
    Card* secondCard = playerHands[0].getCards()[1];

    playerHands[0].clear();
    playerHands[0].addCard(firstCard);

    Hand splitHand;
    splitHand.addCard(secondCard);

    playerHands.push_back(splitHand);

    firstCard->setPosition(10.0f, 320.0f);
    secondCard->setPosition(10.0f, 490.0f);

    // Draw one card for each hand
    currentHand = 0;
    drawCard();

    currentHand = 1;
    drawCard();

    // Begin playing the first hand
    currentHand = 0;

    playerLabel->setText("HAND 1: " +
        std::to_string(playerHands[0].getValue()));

    bank->setTotal(betTotal * 2);

    displayButtons(false, false, true, true, false, false);
}

void LevelScene::drawCard()
{
    Card* card = deck->dealCard();

    float positionY = 320.0f;

    if (currentHand == 1)
    {
        positionY = 490.0f;
    }

    card->setPosition(
        10.0f + (playerOffsetX *
            playerHands[currentHand].getCards().size()),
        positionY
    );

    card->setFrame(card->getObjectID());

    playerHands[currentHand].addCard(card);

    addGameObject(card, 3);
}

void LevelScene::dealDealer()
{
    // Reveal the dealer's hidden card
    for (auto card : dealerHand.getCards())
    {
        card->setFrame(card->getObjectID());
    }

    // Dealer draws until at least 17
    while (dealerHand.getValue() < 17)
    {
        Card* card = deck->dealCard();

        card->setPosition(
            10.0f + (playerOffsetX * dealerHand.getCards().size()),
            80.0f
        );

        card->setFrame(card->getObjectID());

        dealerHand.addCard(card);
        addGameObject(card, 3);
    }

    dealerLabel->setText("DEALER: " +
        std::to_string(dealerHand.getValue()));
}

void LevelScene::roundResult()
{
    int dealerTotal = dealerHand.getValue();
    int totalPayout = 0;

    bool dealerBlackjack = dealerTotal == 21 &&
        dealerHand.getCards().size() == 2;

    std::string result = "";

    for (int i = 0; i < playerHands.size(); i++)
    {
        int playerTotal = playerHands[i].getValue();
        int payout = 0;

        bool playerBlackjack = playerHands.size() == 1 &&
            playerTotal == 21 &&
            playerHands[i].getCards().size() == 2;

        std::string handResult;

        if (playerTotal > 21)
        {
            handResult = "BUST";
        }
        else if (playerBlackjack && dealerBlackjack)
        {
            payout = betTotal;
            handResult = "PUSH";
        }
        else if (dealerBlackjack)
        {
            handResult = "LOSE";
        }
        else if (playerBlackjack)
        {
            payout = betTotal * 5 / 2;
            handResult = "BLACKJACK!";
        }
        else if (dealerTotal > 21 || playerTotal > dealerTotal)
        {
            payout = betTotal * 2;
            handResult = "WIN";
        }
        else if (playerTotal == dealerTotal)
        {
            payout = betTotal;
            handResult = "PUSH";
        }
        else
        {
            handResult = "LOSE";
        }

        totalPayout += payout;

        if (playerHands.size() == 2)
        {
            result += "H" + std::to_string(i + 1) +
                ": " + handResult + " ";
        }
        else
        {
            result = handResult;
        }
    }

    playerLabel->setText(result);

    wallet->setTotal(wallet->getTotal() + totalPayout);

    bank->reset();

    if (wallet->getTotal() < 2)
    {
        playerLabel->setText("GAME OVER - OUT OF CREDITS");

        displayButtons(false, false, false, false, false, false);
    }
    else
    {
        displayButtons(true, false, false, false, false, false);
    }
}

void LevelScene::surrender()
{
    // Check if a round is active
    if (!hitBtn->isVisible())
    {
        return;
    }

    // Cannot surrender after spliting
    if (playerHands.size() != 1)
    {
        return;
    }

    // Surrender is only available on the first two cards
    if (playerHands[currentHand].getCards().size() != 2)
    {
        return;
    }


    int refund = betTotal / 2;

    wallet->setTotal(wallet->getTotal() + refund);

    playerLabel->setText("SURRENDER");

    bank->reset();

    if (wallet->getTotal() < 2)
    {
        playerLabel->setText("GAME OVER - OUT OF CREDITS");

        displayButtons(false, false, false, false, false, false);
    }
    else
    {
        displayButtons(true, false, false, false, false, false);
    }
}