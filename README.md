# Controle de VCA e VCF com C2000

Este projeto implementa a geração das tensões de controle para um VCA e um VCF utilizando os DACs internos do C2000.

O objetivo é permitir o ajuste da frequência central do filtro VCF e do ganho do amplificador VCA diretamente por variáveis no código, que também podem ser alteradas em tempo real pelo depurador.

## Saídas analógicas utilizadas

| Função | Pino Analógico | Pino |
|---|---|---|
| VCA | AA0 | Conector J3 - pino 30 |
| VCF | AA1 | Conector J7 - pino 70 |

As saídas são atualizadas continuamente no laço principal do programa.

## Variáveis principais

```c
volatile float g_f0 = 2500.0f;    // Frequência central desejada do VCF [Hz]
volatile float g_gain = 1.0f;     // Ganho desejado do VCA [V/V]