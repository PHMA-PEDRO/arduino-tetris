#include <LedControl.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
int score = 0;

// 4 matrizes em cascata
LedControl lc = LedControl(12, 11, 10, 4); 

const int joyX = A0; 
const int joyY = A1; 
const int joyBtn = 2; 
const int buzzer = 3;


// (8 colunas x 32 linhas)
byte board[32]; 
byte currentPieceMatrix[4][4]; 
int curRowOffset = 0; 
int curColOffset = 2; 

unsigned long lastFall = 0;
unsigned long fallInterval = 300; 
unsigned long lastMoveTime = 0;
const unsigned long moveInterval = 120; 
unsigned long lastBtnPress = 0;

// peças aleatórias
const byte pecas[7][4][4] = {
  { {0,0,0,0}, {0,1,1,0}, {0,1,1,0}, {0,0,0,0} }, 
  { {0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0} }, 
  { {0,0,0,0}, {0,1,1,1}, {0,0,1,0}, {0,0,0,0} }, 
  { {0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0} }, 
  { {0,0,0,0}, {0,0,1,1}, {0,1,1,0}, {0,0,0,0} }, 
  { {0,0,0,0}, {1,1,1,0}, {1,0,0,0}, {0,0,0,0} }, 
  { {0,0,0,0}, {1,1,1,0}, {0,0,1,0}, {0,0,0,0} }  
};

void setup() {
  lcd.init();
  lcd.backlight(); 
  atualizarLCD();

  for(int i=0; i<4; i++) {
    lc.shutdown(i, false); 
    lc.setIntensity(i, 5); 
    lc.clearDisplay(i);
  }
  pinMode(joyBtn, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
  randomSeed(analogRead(A5));
  resetGame();
}

void loop() {
  unsigned long now = millis();

  if (now - lastFall >= fallInterval) {
    lastFall = now;
    if (canMoveDown()) {
      curRowOffset++;
    } else {
      mergeCurrentIntoBoard();
      clearFullLines();
      if (!spawnPiece()) resetGame();
    }
  }

  handleJoystick();
  render();
}

void atualizarLCD() {
  lcd.clear();
  lcd.setCursor(0, 0);      // Coluna 0, Linha 0
  lcd.print("TETRIS GAME");
  lcd.setCursor(0, 1);      // Coluna 0, Linha 1
  lcd.print("SCORE: ");
  lcd.print(score);
}

bool spawnPiece() {
  int pieceIdx = random(7);
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      currentPieceMatrix[r][c] = pecas[pieceIdx][r][c];
    }
  }
  curRowOffset = 0; 
  curColOffset = 2;
  return !collides(curRowOffset, 0, currentPieceMatrix);
}

bool collides(int rowOff, int colOff, byte piece[4][4]) {
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (piece[r][c] == 1) {
        int dRow = r + rowOff;
        int dCol = c + curColOffset + colOff;
        if (dRow >= 32) return true; // final da última matriz
        if (dCol < 0 || dCol >= 8) return true;
        if (dRow >= 0 && (board[dRow] & (B10000000 >> dCol))) return true;
      }
    }
  }
  return false;
}

bool canMoveDown() {
  return !collides(curRowOffset + 1, 0, currentPieceMatrix);
}

void mergeCurrentIntoBoard() {
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      if (currentPieceMatrix[r][c] == 1) {
        int dRow = r + curRowOffset;
        int dCol = c + curColOffset;
        if (dRow >= 0 && dRow < 32) board[dRow] |= (B10000000 >> dCol);
      }
    }
  }
  tone(buzzer, 400, 20);
}

void clearFullLines() {
  bool marcouPonto = false;
  for (int r = 31; r >= 0; r--) {
    if (board[r] == B11111111) {
      tone(buzzer, 1000, 50);
      score += 10; 
      marcouPonto = true;
      
      for (int y = r; y > 0; y--) board[y] = board[y - 1];
      board[0] = 0;
      r++; 
    }
  }
  if(marcouPonto) {
    atualizarLCD(); // Atualiza a tela se pontuou
  }
}

void rotatePiece() {
  byte next[4][4] = {0};
  for (int r = 0; r < 4; r++) {
    for (int c = 0; c < 4; c++) {
      next[c][3 - r] = currentPieceMatrix[r][c];
    }
  }
  if (!collides(curRowOffset, 0, next)) {
    for (int r = 0; r < 4; r++) {
      for (int c = 0; c < 4; c++) currentPieceMatrix[r][c] = next[r][c];
    }
  }
}

void handleJoystick() {
  unsigned long now = millis();
  int xVal = analogRead(joyX);
  int yVal = analogRead(joyY);
  
  if (digitalRead(joyBtn) == LOW && now - lastBtnPress > 250) {
    rotatePiece();
    lastBtnPress = now;
  }

  if (now - lastMoveTime > moveInterval) {
    if (xVal < 300 && !collides(curRowOffset, -1, currentPieceMatrix)) {
      curColOffset--; lastMoveTime = now;
    }
    if (xVal > 700 && !collides(curRowOffset, 1, currentPieceMatrix)) {
      curColOffset++; lastMoveTime = now;
    }
    if (yVal < 300 && canMoveDown()) {
      curRowOffset++; lastMoveTime = now;   
    }
  }
}

void render() {
  for (int r = 0; r < 32; r++) {
    byte rowData = board[r];

    for (int pr = 0; pr < 4; pr++) {
      if ((pr + curRowOffset) == r) {
        for (int pc = 0; pc < 4; pc++) {
          if (currentPieceMatrix[pr][pc] == 1) {
            int dCol = pc + curColOffset;
            if (dCol >= 0 && dCol < 8) rowData |= (B10000000 >> dCol);
          }
        }
      }
    }

    int addr = r / 8;  
    int row = r % 8;   
    lc.setRow(addr, row, rowData);
  }
}

void resetGame() {
  for (int i = 0; i < 32; i++) board[i] = 0;
  score = 0;
  atualizarLCD();
  spawnPiece();
}