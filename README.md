<<<<<<< HEAD
# 🕹️ Tetris com Arduino, Matriz de LED e OLED

Este é um projeto criado na disciplina de introdução a computação no CIn pelos alunos Ivan Júnior Santana do Nascimento, Pedro Henrique de melo Albuquerque, Christian Daniel Ferreira Sobrinho, Ubiratan Silva e Gustavo Franco seu principal obejetivo sendo de ser um console portátil de Tetris desenvolvido com Arduino. O jogo utiliza uma matriz de LED 8x32 para a jogabilidade e um display OLED para exibir a pontuação em tempo real.

## Funcionalidades
- **Matriz 8x32:** Visualização clara das peças em cascata.
- **Score no OLED:** Contador de pontos integrado via I2C.
- **Efeitos Sonoros:** Buzzer para feedbacks de movimento e linhas completas.
- **Controle Preciso:** Joystick analógico para movimentação e rotação.

## 🛠️ Hardware Necessário
- 1x Arduino (Uno ou Nano)
- 1x Módulo Matriz de LED 4-em-1 (MAX7219)
- 1x Display OLED 0.96" I2C (SSD1306)
- 1x Módulo Joystick Analógico
- 1x Buzzer Ativo/Passivo
- Protoboard e Jumpers

## 📐 Pinagem
| Componente | Pino Arduino |
|------------|--------------|
| Matriz DIN | 12           |
| Matriz CS  | 10           |
| Matriz CLK | 11           |
| OLED SDA   | A4           |
| OLED SCL   | A5           |
| Joystick X | A0           |
| Joystick Y | A1           |
| Joy Button | 2            |
| Buzzer     | 3            |

## 📦 Bibliotecas Utilizadas
- [LedControl](https://github.com/wayoda/LedControl)
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library)
=======
# 🕹️ Tetris com Arduino, Matriz de LED e OLED

Este é um projeto criado na disciplina de introdução a computação no CIn pelos alunos Ivan Júnior Santana do Nascimento, Pedro Henrique de melo Albuquerque, Christian Daniel Ferreira Sobrinho, Ubiratan Silva e Gustavo Franco seu principal obejetivo sendo de ser um console portátil de Tetris desenvolvido com Arduino. O jogo utiliza uma matriz de LED 8x32 para a jogabilidade e um display OLED para exibir a pontuação em tempo real.

## Funcionalidades
- **Matriz 8x32:** Visualização clara das peças em cascata.
- **Score no OLED:** Contador de pontos integrado via I2C.
- **Efeitos Sonoros:** Buzzer para feedbacks de movimento e linhas completas.
- **Controle Preciso:** Joystick analógico para movimentação e rotação.

## 🛠️ Hardware Necessário
- 1x Arduino (Uno ou Nano)
- 1x Módulo Matriz de LED 4-em-1 (MAX7219)
- 1x Display OLED 0.96" I2C (SSD1306)
- 1x Módulo Joystick Analógico
- 1x Buzzer Ativo/Passivo
- Protoboard e Jumpers

## 📐 Pinagem
| Componente | Pino Arduino |
|------------|--------------|
| Matriz DIN | 12           |
| Matriz CS  | 10           |
| Matriz CLK | 11           |
| OLED SDA   | A4           |
| OLED SCL   | A5           |
| Joystick X | A0           |
| Joystick Y | A1           |
| Joy Button | 2            |
| Buzzer     | 3            |

## 📦 Bibliotecas Utilizadas
- [LedControl](https://github.com/wayoda/LedControl)
- [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306)
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library)
>>>>>>> eecf3868e0e1510a1b1ecb8b404df5db63e9929b
