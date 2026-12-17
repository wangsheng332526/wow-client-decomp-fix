# Próximos Passos Imediatos - Tolerância Zero

## Status: ⏳ AGUARDANDO RESULTADOS DO SONARQUBE

CI #23 em execução - resultados aguardados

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