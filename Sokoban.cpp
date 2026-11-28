#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <fstream>
using namespace std;
using namespace sf;







const int tileSize = 64; // map ka har square 64 pixel ka ha
const unsigned int windowW = 960;
const unsigned int windowH = 720;
const int maxRows = 8;

const int maxCols = 13;   // 12 letters aur end mark include ha 
const int maxBoxes = 10;
const int numLvls = 6;



const int numBalloons = 10;


const int title = 0;      // start menu wali screen
const int playing = 1;


const int lvlComplete = 2;
const int vic = 3;  // aakhri level bhi jeet gia ha player
const int stuck = 4;      // box corner ma phans gia ab level jeet nahi saktay ha



const int moveNone = 0;     // koi move wali key nahi press hoi
const int moveBlocked = 1;  // player wall sa  ya  fix box  box sa takra gia ha 
const int moveWalked = 2;   // player khali jaga par chala gia ha
const int movePush = 3;     // player na box ko push kia ha 
const int numImages = 18;



const int imgWall = 0;
const int imgFloor = 1;

const int imgBox = 2;
const int imgBoxOnTarget = 3;
const int imgTarget = 4;
const int imgPlayer = 5;



const int imgBackground = 6;
const int imgTitle = 7;
const int imgLvlClear = 8;




const int imgVic = 9;
const int imgDeadlock = 10;  // box stuck  wali screen
const int imgHudFirst = 11;  // level 1 ki top bar, baqi levels ki bars is ka baad aati ha one by one 
const int imgBalloon = 17;




const char imageNames[numImages][30] = { "images/wall.png", "images/floor.png", "images/box.png", "images/box_on_target.png", "images/target.png","images/player.png", "images/background.png", "images/title.png", "images/level_clear.png","images/victory.png", "images/deadlock.png",
"images/hud1.png", "images/hud2.png", "images/hud3.png", "images/hud4.png", "images/hud5.png", "images/hud6.png", "images/balloon.png" };



const char lvlFiles[numLvls][20] = { "levels/level1.txt", "levels/level2.txt", "levels/level3.txt","levels/level4.txt", "levels/level5.txt", "levels/level6.txt" };


char grid[maxRows][maxCols];  // map jis ma # wall ha aur khali jaga floor
int numRows = 0;


int playerX = 0;  // player ka column
int playerY = 0;  // player ki row




int boxX[maxBoxes];    // har box ka column
int boxY[maxBoxes];  // har box ki row

int numBoxes = 0;

int targetX[maxBoxes];  // har target ka column
int targetY[maxBoxes];  // har target ki row


int numTargets = 0;

int currentLvl = 0;  // konsa level chal raha ha, 0 matlab level 1
int gameState = title;   // currently kis screen par ha
int moves = 0;


const int numGameKeys = 18;


const Keyboard::Key gameKeys[numGameKeys] = { Keyboard::Key::Enter, Keyboard::Key::Space, Keyboard::Key::Escape, Keyboard::Key::R,Keyboard::Key::W, Keyboard::Key::A, Keyboard::Key::S, Keyboard::Key::D,
Keyboard::Key::Up, Keyboard::Key::Down, Keyboard::Key::Left, Keyboard::Key::Right,Keyboard::Key::Num1, Keyboard::Key::Num2, Keyboard::Key::Num3,Keyboard::Key::Num4, Keyboard::Key::Num5, Keyboard::Key::Num6 };


bool wasPressedBefore[numGameKeys]; // true agar ya key pichlay frame ma bhi press hui thi


Keyboard::Key pressedKeys[numGameKeys];  // is frame ma jo keys abhi abhi press hoi
int pressedKeyCount = 0;   // pressedKeys ma kitni keys ha


float balloonX[numBalloons];  // balloon ki left right jaga
float balloonY[numBalloons];   // balloon ka upar neechay jaga

float balloonSpeed[numBalloons];



// map ki aik row ma kitnay letters ha wo count  karta ha
int rowLength(int row) {

    int len = 0;

    while (grid[row][len] != '\0')
    {
        len++;
    }
    return len;
}




// batata ha ka x y par wall ha ya nahi, map sa bahir bhi wall consider ho gi
bool isWall(int x, int y)
{
    if (y < 0 || y >= numRows)
        return true;


    if (x < 0 || x >= rowLength(y))
        return true;

    if (grid[y][x] == '#')
        return true;


    return false;
}



// x y par konsa box ha wo search karta  ha, box na ho tu -1 deta ha
int findBox(int x, int y) {

    for (int boxNumber = 0; boxNumber < numBoxes; boxNumber++) {
        if (boxX[boxNumber] == x && boxY[boxNumber] == y)
            return boxNumber;
    }

    return -1;
}




// check karta ha ka x y target wali jaga ha ya nahi
bool isTarget(int x, int y) {

    for (int targetNumber = 0; targetNumber < numTargets; targetNumber++) {
        if (targetX[targetNumber] == x && targetY[targetNumber] == y)
            return true;
    }

    return false;
}


// check karta ha ka box kisi corner ma stuck tu nahi  ho gia
bool isCornerDeadlock(int x, int y) {

    bool wallUpOrDown = isWall(x, y - 1) || isWall(x, y + 1);
    bool wallLeftOrRight = isWall(x - 1, y) || isWall(x + 1, y);


    if (wallUpOrDown && wallLeftOrRight)
        return true;


    return false;
}

// level ki txt file read kar ka map banata ha, aur player targeted boxes  dhoondta ha
void loadLvl(int lvl) {

    ifstream file(lvlFiles[lvl]);

    numRows = 0;
    numBoxes = 0;
    numTargets = 0;
    moves = 0;


    while (numRows < maxRows && file.getline(grid[numRows], maxCols)) {
        int row = numRows;

        for (int column = 0; column < rowLength(row); column++) {

            if (grid[row][column] == '@') {
                playerX = column;
                playerY = row;
            }


            if (grid[row][column] == '$') {
                boxX[numBoxes] = column;
                boxY[numBoxes] = row;
                numBoxes++;
            }

            if (grid[row][column] == '.') {
                targetX[numTargets] = column;
                targetY[numTargets] = row;
                numTargets++;
            }

            if (grid[row][column] != '#')
                grid[row][column] = ' ';
        }
        numRows++;
    }

    file.close();
    gameState = playing;
}




// dekhta ha ka level jeet liya ya koi box stuck ho  gia ha
void checkWinCondition() {

    int boxesOnTarget = 0;

    for (int boxNumber = 0; boxNumber < numBoxes; boxNumber++) {
        if (isTarget(boxX[boxNumber], boxY[boxNumber])) {
            boxesOnTarget++;
        }

        else if (isCornerDeadlock(boxX[boxNumber], boxY[boxNumber])) {
            gameState = stuck;
            return;
        }
    }


    if (boxesOnTarget == numTargets) {
        if (currentLvl == numLvls - 1)
            gameState = vic;
        else
            gameState = lvlComplete;
    }
}




// player ik square ma move karta  ha aur samnay box ho tu usay push  karta  ha
int movePlayer(int stepX, int stepY) {

    int nextX = playerX + stepX;
    int nextY = playerY + stepY;


    if (isWall(nextX, nextY))
        return moveBlocked;


    int result = moveWalked;  // is move ka result jo main ko sound add karnay ka lia  ka lia jata ha 
    int boxNumber = findBox(nextX, nextY);


    if (boxNumber != -1) {

        int boxNextX = nextX + stepX;
        int boxNextY = nextY + stepY;


        if (isWall(boxNextX, boxNextY))
            return moveBlocked;


        if (findBox(boxNextX, boxNextY) != -1)
            return moveBlocked;


        boxX[boxNumber] = boxNextX;
        boxY[boxNumber] = boxNextY;
        result = movePush;
    }

    playerX = nextX;
    playerY = nextY;
    moves++;


    checkWinCondition();
    return result;
}





// balloons ko screen ka neechay rakhta ha so wo  upar uthna shuru kariay
void startBalloons() {

    for (int balloonNumber = 0; balloonNumber < numBalloons; balloonNumber++) {

        balloonX[balloonNumber] = 40.0f + balloonNumber * 92.0f;
        balloonY[balloonNumber] = windowH + (balloonNumber % 4) * 70.0f;
        balloonSpeed[balloonNumber] = 2.0f + (balloonNumber % 3);


    }
}

// har balloon ko thora upar karta ha, jo upar screen  sa nikal jaye wo wapis loop ma move karta ha 
void updateBalloons() {

    for (int balloonNumber = 0; balloonNumber < numBalloons; balloonNumber++) {

        balloonY[balloonNumber] = balloonY[balloonNumber] - balloonSpeed[balloonNumber];


        if (balloonY[balloonNumber] < -120.0f)
            balloonY[balloonNumber] = windowH + 20.0f;
    }
}






// koi bhi picture x y par di gai width height ma  draw karta ha
void drawImage(RenderWindow& window, const Texture textures[], int imageNumber, float x, float y, float width, float height) {

    Sprite sprite(textures[imageNumber]);

    float imageWidth = (float)textures[imageNumber].getSize().x;  // picture ki asli width
    float imageHeight = (float)textures[imageNumber].getSize().y;  // picture ki asli height

    sprite.setScale({ width / imageWidth, height / imageHeight });
    sprite.setPosition({ x, y });


    window.draw(sprite);
}




// screen par white words black border ka sath likhta ha
void drawWords(RenderWindow& window, const Font& font, const char words[], float x, float y, unsigned int size) {

    Text text(font, words, size);
    text.setFillColor(Color::White);


    text.setOutlineColor(Color::Black);
    text.setOutlineThickness(2.0f);
    text.setPosition({ x, y });
    window.draw(text);
}




// poora map draw karta ha yani floor walls targets boxes aur player
void drawGameWorld(RenderWindow& window, const Texture textures[]) {

    int mapWidth = 0;  // map ki sab sa lambi row

    for (int row = 0; row < numRows; row++) {
        if (rowLength(row) > mapWidth)
            mapWidth = rowLength(row);
    }

    float tile = tileSize;
    float leftGap = (windowW - mapWidth * tileSize) / 2.0f;  // left ki khali jaga taa ka map beech ma aaye
    float topGap = (windowH - numRows * tileSize + 50) / 2.0f;   // upar ki khali jaga, top bar ki wajah sa thora neechay



    for (int row = 0; row < numRows; row++) {
        for (int column = 0; column < rowLength(row); column++) {

            int imageNumber = imgFloor;

            if (grid[row][column] == '#')
                imageNumber = imgWall;


            drawImage(window, textures, imageNumber, leftGap + column * tile, topGap + row * tile, tile, tile);
        }
    }


    for (int targetNumber = 0; targetNumber < numTargets; targetNumber++) {
        drawImage(window, textures, imgTarget, leftGap + targetX[targetNumber] * tile, topGap + targetY[targetNumber] * tile, tile, tile);
    }




    for (int boxNumber = 0; boxNumber < numBoxes; boxNumber++) {
        int imageNumber = imgBox;


        if (isTarget(boxX[boxNumber], boxY[boxNumber]))
            imageNumber = imgBoxOnTarget;


        drawImage(window, textures, imageNumber, leftGap + boxX[boxNumber] * tile, topGap + boxY[boxNumber] * tile, tile, tile);
    }


    drawImage(window, textures, imgPlayer, leftGap + playerX * tile, topGap + playerY * tile, tile, tile);
}






// aik picture poori window par lagata ha
void drawFullScreen(RenderWindow& window, const Texture textures[], int imageNumber) {
    drawImage(window, textures, imageNumber, 0.0f, 0.0f, windowW, windowH);
}




// saray balloons unki jaga par draw karta ha
void drawBalloons(RenderWindow& window, const Texture textures[]) {

    for (int balloonNumber = 0; balloonNumber < numBalloons; balloonNumber++) {
        drawImage(window, textures, imgBalloon, balloonX[balloonNumber], balloonY[balloonNumber], 70.0f, 100.0f);
    }

}





// Moves 25 jaisay words aik aik letter kar ka banata ha
void makeMovesText(char text[]) {

    char label[] = "Moves: ";
    int length = 0;

    while (label[length] != '\0') {
        text[length] = label[length];
        length++;
    }


    if (moves == 0) {
        text[length] = '0';
        length++;
    }


    char digits[10];  // number ka digits reverse direction  ma
    int digitCount = 0;
    int numberLeft = moves;   // number ka wo hissa jo abhi digits ma nahi badla



    while (numberLeft > 0) {

        digits[digitCount] = '0' + numberLeft % 10;
        numberLeft = numberLeft / 10;
        digitCount++;
    }


    while (digitCount > 0) {
        digitCount--;
        text[length] = digits[digitCount];
        length++;
    }

    text[length] = '\0';
}




// har frame ma poori screen dobara draw karta ha
void render(RenderWindow& window, const Texture textures[], const Font& font) {

    window.clear();
    drawFullScreen(window, textures, imgBackground);
    drawGameWorld(window, textures);
    drawImage(window, textures, imgHudFirst + currentLvl, 0.0f, 0.0f, windowW, 64.0f);



    char movesText[20];
    makeMovesText(movesText);
    drawWords(window, font, movesText, windowW - 200.0f, 70.0f, 28);



    if (gameState == title) {
        drawFullScreen(window, textures, imgTitle);
        drawWords(window, font, "ENTER: Play     1 - 6: Choose level     ESC: Exit", 110.0f, 640.0f, 28);
    }


    else if (gameState == playing) {
        drawWords(window, font, "Arrows / WASD: Move     R: Restart level", 10.0f, 680.0f, 22);
    }


    else if (gameState == lvlComplete) {
        drawFullScreen(window, textures, imgLvlClear);
        drawBalloons(window, textures);
    }

    else if (gameState == vic) {
        drawFullScreen(window, textures, imgVic);
        drawBalloons(window, textures);
    }

    else if (gameState == stuck) {
        drawFullScreen(window, textures, imgDeadlock);
    }

    window.display();
}






// har key check karta ha aur sirf wo save karta ha jo abhi abhi press hoi ha, pehlay sa press nahi  hui 
void readKeys(bool windowActive) {

    pressedKeyCount = 0;

    for (int keyNumber = 0; keyNumber < numGameKeys; keyNumber++) {

        bool isPressedNow = windowActive && Keyboard::isKeyPressed(gameKeys[keyNumber]);

        if (isPressedNow && !wasPressedBefore[keyNumber]) {
            pressedKeys[pressedKeyCount] = gameKeys[keyNumber];
            pressedKeyCount++;
        }

        wasPressedBefore[keyNumber] = isPressedNow;
    }
}



// naya level select kar ka load karta ha
void chooseLvl(int lvl) {
    currentLvl = lvl;
    loadLvl(currentLvl);
}



int main() {

    RenderWindow window(VideoMode({ windowW, windowH }), "Sokoban: Freshie Survival", Style::Titlebar);
    window.setFramerateLimit(60);



    Texture textures[numImages];

    for (int imageNumber = 0; imageNumber < numImages; imageNumber++) {
        if (!textures[imageNumber].loadFromFile(imageNames[imageNumber])) {
            cout << "Missing image: " << imageNames[imageNumber] << endl;
            return 1;
        }
    }



    for (int lvlNumber = 0; lvlNumber < numLvls; lvlNumber++) {
        ifstream file(lvlFiles[lvlNumber]);

        if (!file) {
            cout << "Missing level file: " << lvlFiles[lvlNumber] << endl;
            return 1;
        }
        file.close();
    }



    Font font;

    if (!font.openFromFile("C:/Windows/Fonts/times.ttf"))
        cout << "Missing font: times.ttf" << endl;



    Music pushSound;
    Music wallSound;
    Music winSound;


    if (!pushSound.openFromFile("sounds/push.wav"))
        cout << "Missing sound: push.wav" << endl;

    if (!wallSound.openFromFile("sounds/wall.wav"))
        cout << "Missing sound: wall.wav" << endl;


    if (!winSound.openFromFile("sounds/win.wav"))
        cout << "Missing sound: win.wav" << endl;



    Music music;


    if (music.openFromFile("sounds/music.wav")) {
        music.setLooping(true);
        music.setVolume(20.0f);
        music.play();
    }
    else {
        cout << "Missing sound: music.wav" << endl;
    }



    loadLvl(currentLvl);
    gameState = title;


    while (window.isOpen()) {
        while (window.pollEvent()) {
        }


        readKeys(window.hasFocus());


        for (int keyNumber = 0; keyNumber < pressedKeyCount; keyNumber++) {

            Keyboard::Key key = pressedKeys[keyNumber];

            bool enter = (key == Keyboard::Key::Enter || key == Keyboard::Key::Space);  // true agar Enter ya Space press hoi ha
            bool restart = (key == Keyboard::Key::R);   // true agar R press howa ha



            if (key == Keyboard::Key::Escape)
                window.close();


            if (gameState == title) {

                if (enter)
                    gameState = playing;


                if (key == Keyboard::Key::Num1)
                    chooseLvl(0);

                if (key == Keyboard::Key::Num2)
                    chooseLvl(1);


                if (key == Keyboard::Key::Num3)
                    chooseLvl(2);


                if (key == Keyboard::Key::Num4)
                    chooseLvl(3);


                if (key == Keyboard::Key::Num5)
                    chooseLvl(4);

                if (key == Keyboard::Key::Num6)
                    chooseLvl(5);

            }

            else if (gameState == playing) {
                int result = moveNone;  // is move ka result taa kay sahi sound chalay


                if (key == Keyboard::Key::W || key == Keyboard::Key::Up)
                    result = movePlayer(0, -1);

                if (key == Keyboard::Key::S || key == Keyboard::Key::Down)
                    result = movePlayer(0, 1);


                if (key == Keyboard::Key::A || key == Keyboard::Key::Left)
                    result = movePlayer(-1, 0);

                if (key == Keyboard::Key::D || key == Keyboard::Key::Right)
                    result = movePlayer(1, 0);

                if (restart)
                    loadLvl(currentLvl);


                if (result == moveBlocked)
                    wallSound.play();


                if (result == movePush)
                    pushSound.play();

                if (gameState == lvlComplete || gameState == vic) {
                    winSound.play();
                    startBalloons();
                }
            }

            else if (gameState == lvlComplete) {

                if (enter)
                    chooseLvl(currentLvl + 1);
            }


            else if (gameState == vic) {
                if (restart)
                    chooseLvl(0);
            }

            else if (gameState == stuck) {
                if (restart)
                    loadLvl(currentLvl);
            }
        }

        if (gameState == lvlComplete || gameState == vic)
            updateBalloons();



        render(window, textures, font);
    }

    return 0;
}
