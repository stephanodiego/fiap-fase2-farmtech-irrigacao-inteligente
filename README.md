# FIAP – Faculdade de Informática e Administração Paulista

## Projeto: FarmTech Solutions – Irrigação Inteligente (Fase 2)

Aluno: Stephano Diego de Souza
RA: rm566890

---

### Objetivo do Projeto

Este projeto tem como proposta criar um sistema de irrigação automatizado utilizando o ESP32 na plataforma Wokwi, representando uma aplicação prática de agricultura inteligente. O sistema monitora a umidade do solo, os níveis de nutrientes (N, P, K) e o pH da terra, tomando decisões automáticas sobre quando ligar ou desligar a bomba de irrigação.

O objetivo é otimizar o uso de água, evitando desperdícios e aumentando a produtividade agrícola por meio de uma aplicação real de IoT e Inteligência Artificial.

---

### Resumo Técnico e Substituições Didáticas

Como o Wokwi não possui sensores agrícolas específicos, foram usados equivalentes de propósito didático:

| Elemento Agrícola | Sensor/Componente usado | Tipo          | Pino ESP32 |
| ----------------- | ----------------------- | ------------- | ---------- |
| Nitrogênio (N)    | Botão verde             | Digital       | GPIO 14    |
| Fósforo (P)       | Botão verde             | Digital       | GPIO 27    |
| Potássio (K)      | Botão verde             | Digital       | GPIO 33    |
| pH da terra       | LDR (Sensor de luz)     | Analógico     | GPIO 34    |
| Umidade do solo   | DHT22                   | Digital       | GPIO 4     |
| Bomba d’água      | Relé                    | Saída Digital | GPIO 26    |

O relé representa a bomba d’água e é ativo em nível LOW, ou seja, quando o pino é zerado a bomba liga.

O LDR, normalmente usado para medir luminosidade, neste caso simula o pH do solo. O valor analógico (0 a 4095) é convertido para uma escala de 0 a 14, representando o pH. Essa adaptação foi feita para trazer uma leitura contínua ao projeto.

---

### Cultura Escolhida: Tomate

O tomate foi escolhido por ser uma cultura sensível ao pH e à umidade do solo.

| Parâmetro            | Faixa ideal               |
| -------------------- | ------------------------- |
| pH                   | 6,0 a 6,8                 |
| Umidade do solo      | 45% a 55%                 |
| Nutrientes (N, P, K) | Todos em níveis adequados |

A irrigação é ativada ou desativada conforme os valores monitorados pelos sensores.

---

### Lógica de Decisão (Irrigação)

1. Caso normal: se a umidade cair abaixo de 45%, a irrigação é ligada.
2. pH fora da faixa: se o valor estiver fora de 6,0 a 6,8, o limite cai para 35%, evitando excesso de água que poderia agravar o desequilíbrio do solo.
3. NPK baixo: se qualquer botão estiver pressionado, indicando nutriente baixo, a irrigação só liga se a umidade estiver abaixo de 30%.
4. Previsão de chuva: quando ativado (via Serial ou Python), o limite é 25%.
5. Desligamento: quando a umidade atinge 50% ou mais, a bomba é desligada.

Essa lógica cria uma hierarquia de decisão em que a irrigação depende de múltiplos fatores, evitando acionamentos repetitivos e economizando recursos.

---

### Código C++ (ESP32 / Arduino)

O código lê os sensores, aplica a lógica de decisão e exibe as informações no Serial Monitor. O usuário pode enviar comandos para simular previsão de chuva:

* R1: indica chuva prevista.
* R0: desativa a previsão de chuva.

Esses comandos simulam a integração com APIs meteorológicas de forma simples e manual.

---

### Integração Python (Opcional 1)

O script weather_fetch.py utiliza a API do OpenWeather para prever chuva. O retorno é um JSON simples, por exemplo:

{"rainSoon": true, "checkedAtUTC": "2025-10-15T14:30:00Z"}

Esse valor pode ser copiado e usado no código C++ ou enviado pelo Serial Monitor. Essa integração demonstra a conexão entre IoT e análise de dados.

---

### Análise em R (Opcional 2)

O script analysis.R faz uma análise simples calculando a média móvel das últimas leituras de umidade. Essa análise permite avaliar se a irrigação deve ser acionada com base em dados históricos. É uma introdução à aplicação de Data Science para decisões em IoT agrícola.

---

### Estrutura de Pastas do Projeto

```
.github/            Arquivos de configuração do GitHub
assets/             Imagens e diagramas (ex: wokwi_layout.png)
config/             Arquivos de configuração (wokwi.toml, platformio.ini)
document/           Documentos e relatórios do projeto
scripts/            Scripts Python e R
src/                Código-fonte principal (main.cpp)
README.md           Documentação geral do projeto
```

---

### Como Executar o Projeto

1. Abrir o projeto no VSCode com a extensão PlatformIO.
2. Compilar o firmware (as bibliotecas DHT já estão listadas no arquivo platformio.ini).
3. Executar no simulador Wokwi, utilizando os arquivos diagram.json e wokwi.toml.
4. Acompanhar os dados no Serial Monitor e enviar comandos R1 e R0 conforme desejado.

---

### Comandos Git para Publicar no Repositório

Após criar o repositório no GitHub com o nome `fiap-fase2-farmtech-irrigacao-inteligente`, utilize os comandos abaixo para subir o projeto local:

```
git init
git add .
git commit -m "Projeto FIAP Fase 2 - FarmTech Solutions"
git branch -M main
git remote add origin https://github.com/stephanodiego/fiap-fase2-farmtech-irrigacao-inteligente.git
git push -u origin main
```

---

### Roteiro Sugerido para o Vídeo (até 5 minutos)

1. Introdução: apresentar o objetivo e a importância do projeto.
2. Demonstração dos sensores: mostrar o circuito e as substituições didáticas.
3. Lógica de decisão: explicar como a irrigação reage às condições do solo.
4. Teste prático: demonstrar o funcionamento com variação de sensores.
5. Conclusão: destacar os benefícios e possíveis melhorias futuras.

---

### Observação Pessoal

Durante o desenvolvimento, percebi que pequenas variações no LDR geravam grandes mudanças no valor de pH simulado, o que exigiu alguns ajustes para estabilizar a leitura. Também notei que o sensor DHT22 reage rapidamente às mudanças no simulador, o que ajudou a validar o funcionamento da histerese no código. O projeto foi uma boa oportunidade para compreender de forma prática como a IoT e a programação embarcada podem ser aplicadas na agricultura, trazendo eficiência e sustentabilidade.

---

### Histórico de Versões

* 0.1.0 – 15/10/2025: Estrutura inicial, lógica de irrigação, integração Python e R.

---

Autor: Stephano Diego de Souza – rm566890
Disciplina: Inteligência Artificial – FIAP
