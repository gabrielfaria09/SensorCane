# SensorCane 🦯⚡

> **Aviso:** Este projeto é atualmente um **protótipo em desenvolvimento**. O código e o circuito atuais cobrem a lógica principal de detecção e resposta tátil em ambiente simulado (Wokwi), existindo funcionalidades e aperfeiçoamentos em aberto para a versão final.

**SensorCane** é uma bengala inteligente baseada no microcontrolador ESP32, projetada para auxiliar a mobilidade e percepção de obstáculos por pessoas com deficiência visual. 

---

## 👥 Equipe de Desenvolvimento

* **Erick Breno**
* **Gabriel Faria**
* **Enzo Donadon**
* **Davi Luna**
* **Ivan Frederici**

---

## 🚀 Funcionalidades do Protótipo

- [x] **Chave de Ativação (ON/OFF):** Liga/desliga o circuito ligando o pino digital ao GND (`INPUT_PULLUP`).
- [x] **Indicador de Estado:** LED visual (Azul no simulador) para indicar quando o sistema está ativo.
- [x] **Detecção de Obstáculos:** Leitura de distâncias via sensor ultrassônico (faixa operacional de **5 cm** a **70 cm**).
- [x] **Feedback Tátil Proporcional:** Controle via PWM da intensidade do motor de vibração à medida que a bengala se aproxima do obstáculo (representado por um LED Vermelho na simulação).

---

## 🛠️ Hardware & Pinagem (ESP32)

### Componentes Utilizados
| Componente | Quantidade | Função no Projeto | Modelo (Wokwi) |
| :--- | :---: | :--- | :--- |
| **ESP32 DevKit V1** | 1 | Microcontrolador principal | `board-esp32-devkit-v1` |
| **HC-SR04** | 1 | Sensor ultrassônico de distância | `wokwi-hc-sr04` |
| **Slide Switch** | 1 | Interruptor Ligar/Desligar | `wokwi-slide-switch` |
| **LED Azul** | 1 | Indicador de estado ativo | `wokwi-led` |
| **LED Vermelho** | 1 | Simulação do Motor de Vibração (PWM) | `wokwi-led` |
| **Resistores 220Ω** | 2 | Limitadores de corrente para os LEDs | `wokwi-resistor` |

### Tabela de Mapeamento de Pinos
| Pino ESP32 | Componente | Sinal/Função | Variável no Código |
| :---: | :--- | :--- | :--- |
| **GPIO 5** | Sensor Ultrassônico | Trigger (`TRIG`) | `TRIG` |
| **GPIO 18** | Sensor Ultrassônico | Echo (`ECHO`) | `ECHO` |
| **GPIO 19** | Motor / LED Alerta | PWM (Intensidade) | `MOTOR` |
| **GPIO 4** | LED de Estado | Sinal Digital (HIGH/LOW) | `LED` |
| **GPIO 23** | Interruptor | Entrada Digital (`PULLUP`) | `INT` |
| **5V / VIN** | VCC do Sensor | Alimentação | — |
| **GND** | Linha de Terra | Referência Comum | — |

---

## 🧠 Lógica de Funcionamento

1. **Ativação:** Ao mudar a chave para a posição ativa (conectada ao GND), o pino `23` lê `LOW` e o LED indicador (pino `4`) acende.
2. **Medição:** O microcontrolador envia um pulso de 10µs no pino `TRIG` e calcula a duração da resposta no pino `ECHO`. A distância é convertida usando a velocidade do som:
   $$\text{Distância (cm)} = \frac{\text{Duração (µs)} \times 0.034}{2}$$
3. **Mapeamento de Vibração:**
   - **$d > 70\text{ cm}$:** Motor desligado (`PWM = 0`).
   - **$5\text{ cm} \le d \le 70\text{ cm}$:** Vibração proporcional mapeada linearmente entre $50$ e $255$.
   - **$d < 5\text{ cm}$:** Vibração em intensidade máxima (`PWM = 255`).

---

## 📌 Funcionalidades Faltantes & Próximos Passos (Roadmap)

Como o projeto está em fase de prototipagem, as seguintes melhorias estão planejadas:

- [ ] **Hardware Real:** Substituição do LED vermelho por um motor ERM/LRA com driver de acionamento (transistor/MOSFET).
- [ ] **Alimentação Autônoma:** Integração de circuito de carga e bateria LiPo/18650 para uso portátil.
- [ ] **Novos Sensores:** Adição de múltiplos sensores de distância (para cobrir degraus e obstáculos à altura da cabeça).
- [ ] **Conectividade sem Fio:** Integração via Bluetooth / Wi-Fi com smartphone para emissão de alertas sonoros e localização GPS.
- [ ] **Design Ergonômico:** Modelagem e impressão 3D de uma manopla leve e resistente para acoplar os circuitos.

---

## 💻 Como Simular no Wokwi

1. Abra o ambiente de simulação [Wokwi](https://wokwi.com/).
2. Carregue o arquivo `sketch.ino` na aba de código C++.
3. Carregue o arquivo `diagram.json` para configurar as conexões dos componentes no ESP32.
4. Inicie a simulação.
