# Fresh Guard

**Sistema IoT de baixo custo que avisa quando carnes, peixes e laticínios começam a estragar, detectando a amônia liberada pelo alimento.**


## 💡 O problema

Cerca de um terço dos alimentos produzidos no mundo é desperdiçado. Em casa, a decisão de comer ou jogar fora costuma depender só da validade, da aparência e do cheiro, que nem sempre mostram o estado real do alimento, principalmente depois que a embalagem é aberta.

##  Como funciona

Quando um alimento rico em proteína começa a estragar, as bactérias liberam **amônia (NH₃)**, um gás que pode ser detectado antes de o cheiro ficar forte. O Fresh Guard mede esse gás a cada 2 segundos e classifica o alimento:



## Acompanhe pelo celular, sem internet

O próprio ESP32 cria uma rede Wi-Fi chamada **FreshGuard**. É só conectar o celular e abrir **192.168.4.1** no navegador, sem instalar aplicativo.


- Estado do alimento com cor e escala de ppm
- Temperatura e umidade do local
- Gráfico com o histórico dos últimos 30 minutos
- Botão para calibrar o sensor em ar limpo
- Botão para silenciar o alarme por 10 minutos
- Aviso de variação brusca (ex.: porta da geladeira aberta)
- Aviso quando a conexão com o dispositivo cai
- Modo de simulação com potenciômetro para testes





##  Equipe

Projeto desenvolvido na disciplina de Conectividade em Sistemas Ciberfísicos, no curso de Engenharia de Software da Pucpr

- Arthur Potzmann
- Arthur Ribeiro Bueno
- Gabriel dos Santos
- Lais Quirino 
- Théo Cantelli
