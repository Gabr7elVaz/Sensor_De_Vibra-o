# Monitoramento de Vibração Estrutural

O sistema realiza a leitura contínua dos eixos X, Y e Z, aplica uma tara automática (calibração baseada no repouso) para anular a força da gravidade e calcula a magnitude da vibração para detectar anomalias e impactos mecânicos na estrutura.

---

## 🔌 Conexões de Hardware (Pinout)

O sensor MMA7361 possui saída analógica e exige que o pino `Sleep` esteja em nível alto para operar. As conexões no **ESP32-C3 Super Mini** devem ser feitas conforme a tabela abaixo:

| Pino MMA7361 | Pino ESP32-C3 | Função / Observação |
| :--- | :--- | :--- |
| **3V3** | `3.3V` | Alimentação do módulo |
| **GND** | `GND` | Terra comum |
| **X** | `GPIO 0` | Leitura analógica do Eixo X |
| **Y** | `GPIO 1` | Leitura analógica do Eixo Y |
| **Z** | `GPIO 3` | Leitura analógica do Eixo Z |
| **Sleep** | `3.3V` | **Obrigatório:** Mantém o sensor acordado |
| **g-Select**| `GND` | Configura a sensibilidade para ±1,5g (alta precisão) |

*(Nota: Os pinos 5V, Selftest e 0g-Detect não são utilizados neste projeto).*

---

## 🛠️ Requisitos de Software

Para compilar, fazer o upload e visualizar os gráficos em tempo real, utilizamos o seguinte ambiente:

*   Extensão **PlatformIO IDE** (para gerenciamento do framework Arduino)
*   Extensão **Teleplot** (para plotagem dos gráficos de vibração)
