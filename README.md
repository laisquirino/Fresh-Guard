Fresh Guard
Sistema IoT de monitoramento de frescor de alimentos proteicos (carnes, laticínios e derivados), pensado para uso em cozinhas domésticas e comerciais. Desenvolvido para a disciplina de Conectividade em Sistemas Ciberfísicos — PUCPR.
Equipe: Arthur Potzmann, Arthur Ribeiro, Gabriel dos Santos, Lais Quirino, Théo Cantelli.
O problema
Um terço de todo alimento produzido no mundo é desperdiçado, boa parte disso em cozinhas (domésticas e de restaurantes), onde alimentos ficam guardados sem que ninguém saiba exatamente até quando ainda estão bons para consumo. Isso leva tanto a descarte desnecessário quanto, em casos piores, ao consumo de alimento já deteriorado.
A solução
O Fresh Guard monitora continuamente o ambiente de armazenamento de um alimento proteico usando um sensor de amônia (NH₃) — gás liberado quando bactérias começam a decompor proteínas — combinado com temperatura e umidade. Com base nessas leituras, o sistema classifica o alimento em três estágios e avisa o usuário por múltiplos canais: dashboard web, display OLED, LEDs coloridos e buzzer.
Faixa de NH₃	Status	Indicação
0–10 ppm	Fresco	LED verde
10–30 ppm	Moderado / Sour-Aging	LED amarelo
> 30 ppm	Perigo / Estragado	LED vermelho + buzzer
Arquitetura / Hardware
ESP32 DevKit — microcontrolador central, Wi-Fi integrado, hospeda o dashboard web localmente (sem depender de nuvem externa).
MQ-137 — sensor de gás amônia (NH₃), entrada analógica.
DHT22/AM2302 — sensor de temperatura e umidade, usado para contextualizar a leitura de amônia.
Display OLED 128x64 (SSD1306, I2C) — mostra os valores em tempo real e o status direto no dispositivo, sem precisar abrir o navegador.
LEDs (verde/amarelo/vermelho) — indicação visual imediata do status.
Buzzer ativo 5V — alerta sonoro quando o alimento atinge o nível de perigo.
Diagrama de pinos (ESP32 DevKit)
Componente	Pino
MQ-137 (analógico)	GPIO 32
DHT22 (dados)	GPIO 4
OLED SDA	GPIO 21
OLED SCL	GPIO 22
LED Verde	GPIO 26
LED Amarelo	GPIO 27
LED Vermelho	GPIO 14
Buzzer	GPIO 25
Estrutura do repositório
```
fresh-guard/
├── firmware/
│   └── fresh_guard.ino      # Código do ESP32 (sensores, display, dashboard web)
├── docs/
│   ├── BOM.md                # Lista de materiais e custos
│   ├── cronograma.md          # Marcos e etapas do projeto
│   └── riscos.md               # Análise de riscos técnicos
└── README.md
```
Como rodar o firmware
Instale no Arduino IDE as bibliotecas: `DHT sensor library` (Adafruit), `Adafruit SSD1306`, `Adafruit GFX Library`, e o suporte de placa ESP32.
Abra `firmware/fresh_guard.ino`, preencha `WIFI_SSID` e `WIFI_PASSWORD` com a rede local.
Selecione a placa ESP32 DevKit no Arduino IDE e grave o código.
Abra o Monitor Serial (115200 baud) para pegar o endereço IP atribuído ao ESP32.
Acesse esse IP em qualquer navegador na mesma rede Wi-Fi para ver o dashboard em tempo real.
Limites de escopo do protótipo
Funciona apenas para alimentos proteicos (carnes, laticínios e derivados); não é indicado para frutas e vegetais, que estragam por mecanismos diferentes.
Monitora uma amostra/recipiente por vez, em ambiente controlado.
Os limites de ppm usados na classificação vêm de referências da literatura e de testes próprios, podendo exigir calibração adicional.
Entrega esperada do semestre: protótipo funcional de prova de conceito, não um produto certificado.
Referência de inspiração
Mumbre, T.; Salunkhe, T.; Kadu, R. IoT-Based Food Spoilage Detection System using Ammonia Sensing and Environmental Monitoring. IJERT, 2026.
