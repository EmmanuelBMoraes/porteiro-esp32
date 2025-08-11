# Porteiro Eletrônico com ESP32 e MQTT

![Badge ESP-IDF](https://img.shields.io/badge/ESP--IDF-v5.4.1-blue)

> Firmware para ESP32 que funciona como um "porteiro eletrônico". Ele monitora um botão e, ao ser pressionado, publica uma notificação em um tópico MQTT.

Este firmware demonstra como configurar uma conexão Wi-Fi e um cliente MQTT em um ESP32. O principal objetivo é capturar o evento de um botão pressionado, utilizando o sistema de interrupções do GPIO, e enviar uma mensagem para um broker MQTT informando o estado do pino.

---

## 📖 Índice

- [⚙️ Hardware Necessário](#️-hardware-necessário)
- [🛠️ Tecnologias e Ferramentas](#️-tecnologias-e-ferramentas)
- [🚀 Configuração e Instalação](#-configuração-e-instalação)
- [⚡ Compilação e Gravação](#-compilação-e-gravação)

---

## ⚙️ Hardware Necessário

- Placa de desenvolvimento baseada no ESP32 (qualquer variante)
- 1x Push-button (botão de pulso)
- Protoboard e jumpers

---

## 🛠️ Tecnologias e Ferramentas

Este projeto foi desenvolvido utilizando:

- [**ESP-IDF v5.4.1**](https://docs.espressif.com/projects/esp-idf/en/v5.4.1/esp32/): Framework oficial de desenvolvimento da Espressif.
- **Linguagem C**: Linguagem principal do firmware.
- **FreeRTOS**: Sistema operacional de tempo real que gerencia as tarefas do sistema.
- **MQTT**: Protocolo de mensagens leve para comunicação IoT.

---

## 🚀 Configuração e Instalação

**1. Configurar o Ambiente ESP-IDF**

Caso ainda não tenha, siga o [Guia de Instalação oficial do ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/index.html) para configurar o toolchain, o framework e as variáveis de ambiente.

**2. Clonar o Repositório**

```bash
# 1. Clone o repositório
$ git clone https://github.com/EmmanuelBMoraes/porteiro-esp32

# 2. Acesse a pasta do projeto
$ cd porteiro-esp32
```

---

## 💻 Como Usar

Após a instalação, será preciso clonar outro repositório que lida com lógica de mensagem do telegram e o servidor mqtt mosquitto:

```bash
https://github.com/EmmanuelBMoraes/api-mqtt-telegram
```

Visite o link a cima para mais instruções.

---

## ⚡ Compilação e Gravação

**Abra o Menu de Configuração:**
Execute o seguinte comando no terminal, na pasta raiz do projeto:

```bash
idf.py menuconfig
```

**Configure as Credenciais:**
Dentro da interface de texto, navegue usando as setas do teclado:

    - Vá para `Example Connection Configuration --->`
    - Selecione `WiFi SSID` e insira o nome da sua rede Wi-Fi.
    - Selecione `WiFi Password` e insira a senha da sua rede.
    - Selecione `Broker URL` e insira a url do broker.

**Salve e Saia:** - Pressione a tecla **(S)** para salvar as alterações. - Pressione Enter para confirmar o salvamento. - Pressione a tecla **(Q)** para sair do menu de configuração.

## Compilar e Gravar

Com as configurações salvas, siga os passos abaixo no terminal do ESP-IDF:

**Conecte o ESP32** ao seu computador via USB.

**Compile e grave o firmware:**

```bash
idf.py build flash
```

**Monitore a saída serial** para verificar os logs de conexão e o status do dispositivo:

```bash
idf.py monitor
```

Você deverá ver mensagens indicando que o ESP32 se conectou ao Wi-Fi e, em seguida, ao broker MQTT, confirmando a inscrição no tópico.
