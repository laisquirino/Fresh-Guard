# 🥩 Fresh Guard

**Sistema IoT de baixo custo que avisa quando carnes, peixes e laticínios começam a estragar, detectando a amônia liberada pelo alimento.**

![ESP32](https://img.shields.io/badge/ESP32-IoT-E7352C?logo=espressif&logoColor=white)
![C++](https://img.shields.io/badge/C++-Arduino_IDE-00979D?logo=arduino&logoColor=white)
![HTML](https://img.shields.io/badge/HTML-CSS-E34F26?logo=html5&logoColor=white)
![JavaScript](https://img.shields.io/badge/JavaScript-F7DF1E?logo=javascript&logoColor=black)

<p align="center">
  <img src="imagens/prototipo.jpg" alt="Protótipo do Fresh Guard montado em protoboard" width="650">
</p>

## 💡 O problema

Cerca de um terço dos alimentos produzidos no mundo é desperdiçado. Em casa, a decisão de comer ou jogar fora costuma depender só da validade, da aparência e do cheiro, que nem sempre mostram o estado real do alimento, principalmente depois que a embalagem é aberta.

## ⚙️ Como funciona

Quando um alimento rico em proteína começa a estragar, as bactérias liberam **amônia (NH₃)**, um gás que pode ser detectado antes de o cheiro ficar forte. O Fresh Guard mede esse gás a cada 2 segundos e classifica o alimento:

<table align="center">
  <tr>
    <td align="center"><img src="imagens/estado-fresco.jpg" width="260"><br>🟢 <b>Fresco</b><br>abaixo de 10 ppm</td>
    <td align="center"><img src="imagens/estado-atencao.jpg" width="260"><br>🟡 <b>Atenção</b><br>10 a 30 ppm</td>
    <td align="center"><img src="imagens/estado-estragado.jpg" width="260"><br>🔴 <b>Estragado</b><br>30 ppm ou mais + alarme sonoro</td>
  </tr>
</table>

## 📱 Acompanhe pelo celular, sem internet

O próprio ESP32 cria uma rede Wi-Fi chamada **FreshGuard**. É só conectar o celular e abrir **192.168.4.1** no navegador, sem instalar aplicativo.

<table>
  <tr>
    <td width="300"><img src="imagens/pagina-web.png" alt="Página web do Fresh Guard" width="280"></td>
    <td>

- Estado do alimento com cor e escala de ppm
- Temperatura e umidade do local
- Gráfico com o histórico dos últimos 30 minutos
- Botão para calibrar o sensor em ar limpo
- Botão para silenciar o alarme por 10 minutos
- Aviso de variação brusca (ex.: porta da geladeira aberta)
- Aviso quando a conexão com o dispositivo cai
- Modo de simulação com potenciômetro para testes

  </td>
  </tr>
</table>

## 🏗️ Arquitetura

<p align="center">
  <img src="imagens/arquitetura.png" alt="Arquitetura do sistema" width="700">
</p>

| Camada | Componentes |
|---|---|
| **Percepção** | MQ-137 (amônia), DHT22 (temperatura e umidade), potenciômetro (simulação) |
| **Processamento** | ESP32: média de 30 leituras, cálculo de ppm, classificação e histórico em buffer circular |
| **Atuação e interface** | LEDs, buzzer, display OLED 128×64 e página web via HTTP + JSON |

## 🔧 Tecnologias

- **Hardware:** ESP32 (NodeMCU-32S), sensor MQ-137, sensor DHT22, display OLED, LEDs, buzzer
- **Firmware:** C++ na Arduino IDE (WiFi, WebServer, Preferences, DHT sensor library, Adafruit SSD1306)
- **Interface:** HTML, CSS e JavaScript, com o gráfico desenhado em canvas, servida pelo próprio ESP32
- **Comunicação:** Wi-Fi em modo ponto de acesso, API HTTP com respostas em JSON

## 🧪 Testes

O sensor foi validado com um algodão com álcool, que também é detectado pelo MQ-137. Em ar limpo, a leitura ficou estável entre 3,7 e 5,0 ppm; com o álcool por perto, subiu para 27 ppm e o sistema passou para **Atenção**; depois de afastar o algodão, voltou sozinho para **Fresco**.

<p align="center">
  <img src="imagens/monitor-serial.png" alt="Leituras no Monitor Serial durante o teste" width="650">
</p>

> ⚠️ Os testes foram feitos com álcool, não com alimentos reais. Os limites de 10 e 30 ppm são experimentais.

## 📄 Documentação

Circuito completo, ligações dos pinos, equações, calibração, testes e resultados estão no **[Relatório do Projeto](Relatorio_do_Projeto.pdf)**.

## 🚀 Próximos passos

- Usar temperatura e umidade para corrigir o cálculo de ppm
- Testar com diferentes alimentos dentro da geladeira
- Criar um gabinete para o dispositivo
- Enviar os dados para um servidor ou aplicativo via MQTT

## 👥 Equipe

Projeto desenvolvido na disciplina de Conectividade em Sistemas Ciberfísicos, no curso de Engenharia de Software da **PUCPR**.

- Arthur Potzmann
- Arthur Ribeiro Bueno
- Gabriel dos Santos
- Lais Quirino · [@laisquirino](https://github.com/laisquirino)
- Théo Cantelli
