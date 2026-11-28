# Projetos Arduino Uno

Repositório de estudos e projetos práticos com **Arduino Uno**, evoluindo do mais simples ao mais completo.

## Trilha de Projetos

| # | Projeto | Componentes principais | Status |
|---|---|---|---|
| 01 | [Semáforo Básico](01_semaforo_basico/01_semaforo_basico.ino) | 3 LEDs (verde, amarelo, vermelho), 3 resistores (220 Ω) | Concluído |
| 02 | [Semáforo com Botão de Pedestre](02_semaforo_pedestre/02_semaforo_pedestre.ino) | + chave tátil (`INPUT_PULLUP`) | Concluído |
| 03 | [Semáforo com Modo Noturno](03_semaforo_noturno/03_semaforo_noturno.ino) | + fotoresistor (LDR) + resistor 10 kΩ | Código pronto (próximo) |
| 04 | Medidor de Luminosidade | Fotoresistor + 3 LEDs + Serial Monitor | Planejado |
| 05 | Jogo de Reflexo | 3 LEDs + chave tátil + Serial Monitor | Planejado |
| 06 | Alarme de Luz | Fotoresistor + chave tátil + LEDs | Planejado |
| 07 | Cofre com Senha Morse | Chave tátil + 3 LEDs | Planejado |

## Como compilar e enviar (via `arduino-cli`)

```powershell
arduino-cli compile --upload -p COM3 --fqbn arduino:avr:uno 01_semaforo_basico
```
