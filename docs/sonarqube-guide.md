# Guia de Uso do SonarQube

## Como usar esta seção

O SonarQube fornece insights sobre a qualidade do código. Este guia explica como usar esses insights de forma prática.

## Prioridades

### 1. Foco em Bugs Críticos

Os bugs críticos são prioridades absolutas. Eles podem:
- Causar crashes
- Corromper dados
- Expor informações sensíveis

**Ação:** Corrigir imediatamente.

### 2. Vulnerabilidades

Especialmente relevantes para um servidor de jogos:
- Buffer overflows
- SQL injection (mesmo em código C++, pode ter strings de senha)
- Uso de funções perigosas (`gets`, `strcpy` sem limites)

**Ação:** Corrigir ou justificar o risco.

### 3. Code Smells

Problemas de código que não são bugs, mas indicam:
- Código duplicado
- Complexidade excessiva
- Classe muito grande

**Ação:** Refatorar gradualmente.

## Triagem Prática

### Passo 1: Verificar se é relevante

Antes de abrir uma issue, pergunte:
1. **Esse código é do nosso projeto ou de terceiros?** → Ignore
2. **Esse arquivo é gerado automaticamente?** → Ignore
3. **Este é um comportamento intencional?** → Documente como exceção

### Passo 2: Consultar a documentação

Verifique `docs/06-sonar-improvement.md` para:
- Exclusões já configuradas
- Padrões de qualidade aceitos
- Decisões arquiteturais conhecidas

### Passo 3: Criar a issue

Use o template `SONAR-XXX`:
- Título claro: `SONAR: [regra] - [arquivo]`
- Descreva o problema
- Sugira uma solução

## Regra de Ouro

> **Não conserte tudo de uma vez.** Prefira pequenas melhorias gradualmente.

O objetivo é melhoria contínua, não "projeto torno".

## Exemplo de Triagem

```
Regra: "Method is too long" (S1136)
Arquivo: client/WoW/Source/WorldClient/MapLoad.cpp
Função: LoadMap()

Análise:
- Função tem 150 linhas
- Lógica complexa de carregamento
- Não é candidata a refatoração agora

Ação: Criar issue SONAR-042 com tag "technical-debt"
```