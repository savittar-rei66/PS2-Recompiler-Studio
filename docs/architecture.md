# PS2 Recompiler Studio — Arquitetura

## 1. Visão geral

O PS2 Recompiler Studio é um projeto experimental voltado ao estudo e desenvolvimento de uma ferramenta de recompilação de jogos de PlayStation 2 para dispositivos Android com arquitetura ARM64.

O objetivo inicial é utilizar o Samsung Galaxy S21 FE como aparelho de referência.

## 2. Arquitetura principal

O projeto será organizado em módulos independentes:

### Core

Responsável pela lógica central do projeto e pela comunicação entre os módulos.

### CPU

Responsável pelos estudos de interpretação e recompilação das instruções do processador Emotion Engine do PlayStation 2.

### Memory

Responsável pelo gerenciamento e pela representação da memória do sistema PlayStation 2.

### Recompilation

Módulo experimental responsável por estudar a conversão de código do PlayStation 2 para instruções compatíveis com ARM64.

### Graphics

Responsável pela pesquisa e implementação da renderização gráfica, incluindo a comunicação com a GPU do Android.

### Input

Responsável pelo suporte a controles virtuais, Bluetooth e USB.

### Android

Responsável pela interface do aplicativo, configurações e integração com o sistema Android.

## 3. Referência tecnológica

O ARMSX2 será estudado como referência técnica para compreender a arquitetura de emulação de PlayStation 2 em dispositivos ARM64.

Qualquer reutilização de código deverá respeitar a licença original do projeto.

## 4. Plataforma inicial

- Sistema operacional: Android.
- Arquitetura-alvo: ARM64.
- Aparelho de referência: Samsung Galaxy S21 FE.
- Interface: inspirada no PlayStation 2 clássico.

## 5. Etapas de desenvolvimento

1. Definição da arquitetura do projeto.
2. Organização dos módulos.
3. Estudo da arquitetura do PlayStation 2.
4. Pesquisa sobre recompilação para ARM64.
5. Desenvolvimento experimental do núcleo.
6. Integração com Android.
7. Testes de compatibilidade e desempenho.

## 6. Estado atual

O projeto está em fase inicial de planejamento e organização da arquitetura.

A recompilação efetiva de jogos ainda não foi implementada.
