# Tetris com Arduino

Console portátil de Tetris com Arduino. O jogo roda em uma matriz de LED 8x32, é controlado por joystick e mostra a pontuação em um display LCD 16x2.

Projeto em equipe da disciplina de Introdução à Computação, no CIn-UFPE.

## Funcionalidades

- **Matriz 8x32:** quatro módulos 8x8 em cascata formam a tela do jogo
- **7 tipos de peça**, em ordem aleatória
- **Joystick:** move para os lados, acelera a queda e gira a peça ao apertar o botão
- **Pontuação no LCD:** 10 pontos por linha completa
- **Sons no buzzer** quando a peça encaixa e quando uma linha é completada

## Peças necessárias

- 1 Arduino Uno ou Nano
- 1 módulo de matriz de LED 4 em 1 (MAX7219)
- 1 display LCD 16x2 com módulo I2C (endereço `0x27`)
- 1 módulo joystick analógico
- 1 buzzer
- Protoboard e jumpers

## Ligações

| Componente | Pino do Arduino |
|---|---|
| Matriz DIN | 12 |
| Matriz CLK | 11 |
| Matriz CS | 10 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| Joystick X | A0 |
| Joystick Y | A1 |
| Botão do joystick | 2 |
| Buzzer | 3 |

## Como usar

1. Na Arduino IDE, instale as bibliotecas [LedControl](https://github.com/wayoda/LedControl) e LiquidCrystal_I2C.
2. Monte o circuito conforme a tabela acima.
3. Abra o arquivo `main.ino`, escolha a placa e a porta e clique em **Carregar**.

## Equipe

Christian Daniel Ferreira Sobrinho, Gustavo Franco, Ivan Júnior Santana do Nascimento, Pedro Henrique de Melo Albuquerque e Ubiratan Silva.
