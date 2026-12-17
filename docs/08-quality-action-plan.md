# Plano de Ação - Tolerância Zero (98%+ Coverage)

## Objetivo

Zerar bugs críticos, vulnerabilidades e code smells. Atingir 98%+ de cobertura de código.

## Status Atual

✅ Configuração SonarQube isolada (sem ThirdParty)
✅ Infraestrutura de testes criada (GoogleTest)
✅ CI configurado com testes
⏳ Aguardando resultados reais do SonarQube.US

## Pipeline de Qualidade

```
[CI Build] → [SonarQube Scan] → [Bug Fix] → [Security Fix] → [Test Expansion] → [Coverage 98%+]
```

## Estratégia de Correção por Categoria

### 1. Bugs Críticos (ZERO tolerância)

**Prioridade:** Imediata
**Ação:** Corrigir antes de merge

Bugs críticos que causam:
- Crashes
- Corrupção de dados
- Falhas de login
- Problemas de segurança

### 2. Vulnerabilidades (ZERO tolerância)

**Prioridade:** Alta
**Ação:** Corrigir imediatamente

Vulnerabilidades a investigar:
- Buffer overflows em parsing de strings
- Uso de funções perigosas (strcpy, sprintf)
- Validação de input de rede
- Uso de variáveis não inicializadas

### 3. Code Smells (Mínimo)

**Prioridade:** Média
**Ação:** Refatoração gradual

Code smells comuns em decompilação:
- Funções muito longas (herança do binário)
- Código duplicado
- Classes muito grandes

### 4. Cobertura de Código (98%+)

**Prioridade:** Alta
**Ação:** Testes unitários + integração

**Estratégia de coverage:**
1. Testar lógica de jogo (WorldClient, Game)
2. Testar protocolo de rede (Net, WowServices)
3. Testar glue code ( inicialização)
4. Testar algoritmos (criptografia, compressão)

## Plano de Implementação

### Sprint 1: Baseline
- [ ] Executar scan SonarQube
- [ ] Documentar todos os bugs críticos
- [ ] Documentar todas as vulnerabilidades
- [ ] Estabelecer baseline de coverage

### Sprint 2: Correção de Bugs
- [ ] Corrigir bugs críticos identificados
- [ ] Test de regressão para garantir que não quebrou nada

### Sprint 3: Segurança
- [ ] Corrigir vulnerabilidades
- [ ] Adicionar validação de input
- [ ] Revisão de segurança

### Sprint 4: Testes e Coverage
- [ ] Expandir testes para 98%+ coverage
- [ ] Implementar mocks para dependências externas
- [ ] Testes de integração

### Sprint 5: Finalização
- [ ] Zero bugs críticos
- [ ] Zero vulnerabilidades
- [ ] 98%+ coverage confirmada

## Estatísticas Esperadas

Após a configuração correta:
- **Bugs críticos:** 5-20 → 0
- **Vulnerabilidades:** 5-15 → 0
- **Code smells:** 200-500 → < 50
- **Cobertura:** 0% → 98%+

## Como Priorizar

1. **Login/Conexão** - crítico, afeta funcionalidade básica
2. **WorldClient** - renderização e gameplay
3. **Rede** - segurança e estabilidade
4. **Arquivos** - leitura de MPQs, DBCs
5. **Criptografia** - segurança SRP6

## Template de Issue para Correções

```markdown
## SonarQube Issue: [Título]

**Regra:** [nome da regra]
**Arquivo:** `client/WoW/Source/...`
**Severidade:** [Blocker/Critical/Major/Minor]

### Descrição
[Descrição do problema]

### Código Problemático
```cpp
[trecho de código]
```

### Correção Sugerida
[como corrigir]

### Testes Necessários
[quais testes precisam ser adicionados]
```