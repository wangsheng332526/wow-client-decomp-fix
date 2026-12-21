# Próximos Passos Imediatos - Tolerância Zero

## Status: ✅ RESULTADOS OBTIDOS + CI DESTEMPORADO (2026-12-21)

SonarQube (sonarqube.us, projeto `wow-client_wow-3.3.5a-client`): 6182 bugs,
249 vulnerabilities, 1365 code smells; coverage ausente (job SonarQube do CI
#50130107882 falhava antes de gerar cobertura — ver abaixo).

Correções aplicadas nesta rodada:
- `client/CMakeLists.txt`: loop de cobertura sobre `get_cmake_property(TARGETS)`
  retornava `NOTFOUND` e abortava o configure no job SonarQube; substituído por
  opções de diretório (`/Od /Zi`, `/DEBUG:FULL /PROFILE`) herdadas pelos subdirs.
- Testes: 327 testes GoogleTest compilam/linkam/rodam (antes nunca rodaram no CI).
- Workflows `version.yml`, `security-scan.yml`, `team-management.yml` com
  `needs`/job-level `uses:` inválidos corrigidos.

Passo 2 (primeiro lote): `sprintf`→`snprintf` nos 6 sites de
`WowServices/BattlenetLogin.cpp` e `strcpy`→`memcpy` em `Battlenet/Battlenet.cpp`
(regra S6069). SHA1 em `SRP6_Client.cpp` (S4790) e casts de protocolo são
intencionais/fidelidade ao binário 3.3.5a — não trocar.

Nota: push para `origin` bloqueado (repositório GitHub arquivado/read-only);
CI só roda de novo se o remoto for restaurado/forkado.

## Passo 1: Analisar Resultados do SonarQube

### Quando o CI terminar, executar:
```bash
# Verificar status na aba Actions do GitHub
# Acessar https://sonarqube.us/dashboard?id=wow-client_wow-3.3.5a-client
```

### Métricas a obter:
- Bugs críticos (deve ser 0 ou muito baixo)
- Vulnerabilidades (deve ser 0)
- Code smells (priorizar por severidade)
- Coverage (inicialmente 0%, objetivo 98%+)

## Passo 2: Corrigir Bugs Críticos

Estratégia de priorização:

### PRIORIDADE 1 - Login/Autenticação
Arquivos críticos:
- `client/WoW/Source/WowServices/Login.cpp`
- `client/WoW/Source/WowServices/SRP6*.cpp`
- `client/WoW/Source/Battlenet/*`

### PRIORIDADE 2 - WorldClient (Gameplay)
Arquivos críticos:
- `client/WoW/Source/WorldClient/World.cpp`
- `client/WoW/Source/WorldClient/Map*.cpp`
- `client/WoW/Source/WorldClient/Object*.cpp`

### PRIORIDADE 3 - Rede/Segurança
Arquivos críticos:
- `client/WoW/Source/Net/*.cpp`
- `client/WoW/Source/WowConnection*.cpp`

## Passo 3: Aumentar Cobertura de Código

### Estratégia para 98%+:

1. **Testes de Unidade** - expandir testes reais
2. **Testes de Integração** - mock de sistema/arquivos
3. **Testes de Protocolo** - validar pacotes de rede

### Arquivos de teste a criar:
- `Tests/Login_tests.cpp` - autenticação
- `Tests/Net_tests.cpp` - protocolo
- `Tests/WorldClient_tests.cpp` - gameplay básico
- `Tests/MapLoad_tests.cpp` - carregamento de mapas

## Passo 4: Remover Vulnerabilidades

### Tipos comuns em projetcos de decompilação:
- Buffer overflows em strings (strcpy vs strncpy)
- Uso de funções perigosas (sprintf, gets)
- Variáveis não inicializadas
- Validação insuficiente de input

## Passo 5: Zero Code Smells

### Refatoração seletiva:
- Funções longas (> 100 linhas) - dividir
- Código duplicado - extrair
- Classes muito grandes - responsabilidade única

## Comandos para Executar

```powershell
# Build com tests
cmake -S client -B build/tests -G Ninja -DCMAKE_BUILD_TYPE=Debug -DENABLE_TESTS=ON
cmake --build build/tests --target wow_tests --parallel
.\build\tests\wow_tests.exe

# Run SonarQube (quando token configurado)
# O CI fará isso automaticamente

# Verificar results
Get-ChildItem build/tests\*.xml  # coverage results
```

## Template de Issue para Correções

```markdown
## SonarQube Issue: [REGRE - descrição curta]

**Regra:** [nome da regra exata]
**Arquivo:** `client/WoW/Source/caminho/arquivo.cpp`
**Severidade:** [Blocker/Critical/Major]
**Linha:** [número da linha]

### Descrição Detalhada
[O que o problema é]

### Código Problemático
```cpp
[trecho de código problemático]
```

### Correção Sugerida
```cpp
[correção proposta]
```

### Impacto
[O que isso afeta - crashes, segurança, performance?]

### Testes Necessários
[quais testes garantem que a correção funciona]
```