# Estratégia de Testes para 98%+ de Cobertura

## Desafio Real

Este é um projeto de **decompilação de binário** (Wow.exe 3.3.5a). Para atingir 98%+ de cobertura:

### Objetivos
1. Cobertura de código: 98%+
2. Zero bugs críticos
3. Zero vulnerabilidades
4. Zero code smells

## Abordagem

### Fase 1: Infraestrutura de Testes ✅ (Em andamento)

**O que foi criado:**
- `client/Tests/` - diretório de testes
- `CMakeLists.txt` - configuração com `ENABLE_TESTS` option
- GoogleTest v1.14.0 via FetchContent

### Fase 2: Testes de Unidade

Para cada módulo crítico, criar testes:
- `WorldClient/` - renderização, mundos, partículas
- `WowServices/` - conexão, login, SRP6
- `Game/` - lógica de jogo, NPCs, itens
- `Net/` - protocolos, pacotes
- `Glue/` - inicialização, callbacks

### Fase 3: Testes de Integração

**Importante:** O cliente já tem um launcher que pode ser testado:
- Testar login com mock de autenticação
- Testar carregamento de mapa
- Testar UI básica

### Fase 4: Code Coverage Configuração

Atualizar CI para coletar coverage:

```yaml
- name: Build with coverage
  run: cmake -S client -B build/tests -G Ninja -DCMAKE_BUILD_TYPE=Debug -DENABLE_TESTS=ON
  cmake --build build/tests --target wow_tests --parallel

- name: Run tests with coverage
  run: |
    cd build/tests
    ./wow_tests --gtest_output=xml:test-results.xml

- name: Upload coverage
  uses: codecov/codecov-action@v4
```

## Estratégia Realista para 98%+ 

### Por que 98% é extremo para decompilação?

1. **Código herança** - não foi escrito com testes em mente
2. **Dependências externas** - DirectX, Windows API, MPQ
3. **Código gerado** - scripts, XML, strings de localização

### O que realmente importa para 98%

```cpp
// Essencial para cobertura:
// - Funções principais de jogo
// - Lógica de rede
// - Sistema de objetos

// Pode ser excluído do cálculo:
// - Funções stub (return 0/empty)
// - Código de inicialização gráfica
// - Funções de debug
```

## Próximos Passos

1. **Corrigir erros de build dos testes** - atualmente têm include errado
2. **Adicionar mais testes** - preencher placeholders reais
3. **Configurar coverage no CI**
4. **Executar e verificar métricas**

## Tolerância Zero - O que isso significa?

- **Bugs críticos:** ZERO - nenhum pode passar
- **Vulnerabilidades:** ZERO - validação de entrada rigorosa
- **Code smells:** Zero em código novo, minimal em legado
- **Cobertura:** 98% das linhas executáveis

O código de terceiros (ThirdParty) e stubos são excluídos do cálculo.