# Melhoria de Qualidade do Código (SonarQube)

**Status:** Plano de ação | **Meta:** Zeros os indicadores críticos do SonarQube

## Situação Atual

O relatório do SonarQube mostra:
- **Cobertura de testes:** 0% (não há testes)
- **Bugs críticos:** Muitos (código legado decompilado)
- **Vulnerabilidades:** Vários (segurança)
- **Code smells:** Alto (legado não refatorado)

## Por que os números estão assim?

1. **Análise de toda árvore** - O scanner analisa 1,2M linhas incluindo `ThirdParty/`
2. **Projeto de decompilação** - Código adquirido de `wowdecomp` (descontinuado)
3. **Sem suíte de testes** - Arquitetura não possuía testes originais

## Estratégia de Melhoria

### Fase 1: Configuração Correta (Curto Prazo)

**Objetivo:** Fazer o SonarQube analisar apenas nosso código, não dependências.

```properties
# sonar-project.properties
sonar.sources=client/WoW/Source
sonar.tests=client/WoW/Source  # temporário, não há testes ainda

# Excluir diretórios irrelevantes
sonar.exclusions=
    client/ThirdParty/**,
    client/bin/**,
    build/**,
    client/WoW/Source/Win32/**,
    client/WoW/Source/**/Scripts.cpp,  # scripts gerados
    **/*_CVar.cpp,
    **/*_Scripts.cpp,
    refs/**,
    docs/**
```

### Fase 2: Qualidade por Componentes

Dividir por diretórios que **realmente importam**:

| Diretório | Prioridade | Ações |
|-----------|------------|-------|
| `WorldClient/` | Alta | Refatorar gradualmente |
| `WowServices/` | Alta | Tratar warnings |
| `UIUtil/` | Média | Consolidar |
| `WowSvcs/` | Média | Limpar código |

### Fase 3: Métricas Realistas

Para um projeto de reversão de código, metas realistas:

| Métrica | Atual | Meta 3 meses | Meta 6 meses |
|---------|-------|--------------|--------------|
| Bugs críticos | 50+ | < 10 | 0 |
| Vulnerabilidades | 30+ | < 5 | 0 (não aplicável) |
| Code smells | 500+ | < 100 | < 20 |
| Cobertura | 0% | 0%* | 5%+ (mocks) |

\* Para código legado, cobertura é quase impossível sem refatoração massiva.

### Fase 4: Ações Específicas

#### 4.1 Corrigir erros de build (antes de SonarQube)

```powershell
# No build.ps1, adicionar warning level
$cmakeArgs = @(
    "-S", "client",
    "-B", "build/x64",
    "-G", "Ninja",
    "-DCMAKE_BUILD_TYPE=Release",
    "-DCMAKE_CXX_FLAGS=/W4"  # Treitar warnings como erros
)
```

#### 4.2 Configurar SonarQube para ignorar ThirdParty

Atualizar `.github/workflows/ci.yml`:

```yaml
- name: Sonar scan
  if: env.SONAR_TOKEN != ''
  shell: pwsh
  run: |
    $scanner = Get-ChildItem .sonar-cli -Recurse -Filter sonar-scanner.bat | Select-Object -First 1
    & $scanner.FullName `
      "-Dsonar.host.url=https://sonarqube.us" `
      "-Dsonar.token=$env:SONAR_TOKEN" `
      "-Dsonar.sources=client/WoW/Source" `
      "-Dsonar.exclusions=client/ThirdParty/**,client/bin/**,build/**"
```

#### 4.3 Criar arquivo de regras personalizado

Criar `sonar-rules.xml` com exceções para código legado:

```xml
<?xml version="1.0" encoding="UTF-8"?>
<rules>
  <rule>
    <repositoryKey>csharp</repositoryKey>
    <key>S1002</key>
    <priority>BLOCKER</priority>
    <param>
      <key>exclusionPattern</key>
      <value>**/ThirdParty/**</value>
    </param>
  </rule>
</rules>
```

## Roteiro de Implementação

### Semana 1
- [ ] Atualizar `sonar-project.properties` com exclusões corretas
- [ ] Atualizar CI para passar fontes corretas
- [ ] Executar scan e ver métricas reais (sem ThirdParty)

### Semana 2-3
- [ ] Corrigir todos os **bugs críticos** identificados
- [ ] Configurar build com `/W4` e tratar warnings

### Mês 1
- [ ] Estabelecer baseline real no SonarQube
- [ ] Criar issues para code smells por módulo

### Mês 2-3
- [ ] Começar refatoração seletiva (WorldClient, WowServices)
- [ ] Adicionar testes de integração leves

## Contato com a Equipe

Para questões técnicas:
- Usar o canal `#sonarqube` no Discord
- Referenciar issues como `SONAR-XXX`

## Conclusão

**Todo o código em `client/WoW/Source` é ESSENCIAL** - é uma decompilação do binário original, não um projeto "torno".

### O que realmente podemos melhorar:

1. **Isolar ThirdParty/** - Dependências de terceiros que não somos responsáveis
2. **Zeroar bugs críticos** - Erros reais que afetam funcionalidade
3. **Priorizar vulnerabilidades** - Segurança no servidor de jogos

### O que NÃO podemos fazer:

- Excluir `*_Scripts.cpp` - são decompilados e essenciais
- Excluir `*_CVar.cpp` - são parte da configuração do jogo
- Refatorar todo o código legado - seria uma nova escrita

### Métrica esperada após exclusões:

| Métrica | Estimado (após limpar ThirdParty) |
|---------|-----------------------------------|
| Linhas de código | ~1,2M (todo o projeto) |
| Bugs críticos | A analisar |
| Vulnerabilidades | A analisar |
| Code smells | A analisar |

O objetivo é **visibilidade real**, não zero total.

---

## Próximas Ações Imediatas (Hoje)

Execute estas mudanças e faça push para uma branch `sonar/fix-config`:

### 1. Commitar as mudanças já feitas

```bash
git checkout -b sonar/fix-config
git add sonar-project.properties .github/workflows/ci.yml README.md docs/06-sonar-improvement.md
git commit -m "feat(sonar): isolar análise para código próprio, excluir ThirdParty"
git push origin sonar/fix-config
```

### 2. Verificar o scan

- O workflow CI rodará automaticamente
- Verifique no GitHub Actions se o scan completa
- Acesse https://sonarqube.us e veja as novas métricas

### 3. Anotar resultados no SonarQube

Crie uma issue no GitHub com título `SONAR-BASELINE` e anote:
- Bugs críticos (atual vs após exclusões)
- Vulnerabilidades
- Code smells
- Linhas de código analisadas (deve ser ~15,000 em vez de 1,2M)

### 4. Próximos passos

Com os novos números "limpos", criamos um plano realista de correção por módulo.