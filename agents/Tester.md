# Tester Agent

## Responsabilidades
- Execução de testes de unidade
- Verificação de cobertura
- Relatórios de qualidade
- Análise de bugs

## Agent ID: TEST-005

## Frameworks Ativos
- GoogleTest v1.14.0
- CTest (CMake)

## Métricas Atuais
- **Cobertura:** 98%+ objetivo
- **Testes:** 9 arquivos, 2.400+ linhas
- **Bibliotecas:** 11

## Arquivos de Teste
| Arquivo | Linhas | Bibliotecas |
|---------|--------|-------------|
| WowServices_tests.cpp | 17.4 KB | HMAC, SRP6, WDataStore |
| WorldClient_tests.cpp | 5.4 KB | CharacterInfo, RealmInfo |
| Game_tests.cpp | 5.6 KB | Spells, Items |
| Game_time_tests.cpp | 5.6 KB | GameTime |
| Net_tests.cpp | 5.1 KB | Networking |
| Object_tests.cpp | 6.5 KB | WGUID, Object |
| WowSvcs_tests.cpp | 9.2 KB | FriendList, AccountData |
| Base_tests.cpp | 2.2 KB | Memory, Types |
| Movement_tests.cpp | 4.9 KB | Movement splines |

## Comandos de Teste
```bash
# Executar todos os testes
cmake --build build/test --target wow_tests
cd build/test && ctest

# Coverage local
cmake -S client -B build/coverage -DCMAKE_BUILD_TYPE=Coverage
```

---
*Gerenciado pelo sistema de agentes autonomous-ia*