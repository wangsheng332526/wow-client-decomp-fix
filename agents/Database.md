# Database Administrator Agent

## Responsabilidades
- Estrutura de dados
- Cache de objetos
- Arquivos MPQ
- Banco de dados do jogo

## Agent ID: DBA-008

## Estruturas de Dados Chave
- `WDataStore` - Gerenciamento de memória
- `CHARACTER_INFO` - Dados de personagem
- `REALM_INFO` - Informações de realm
- `ITEM` - Sistema de itens

## Arquivos Críticos
```
client/WoW/Source/WowServices/
  WDataStore.cpp/h
  RealmConnection.cpp/h
  Login.cpp

client/WoW/Source/Object/
  CharacterInfo.h
  Item.cpp/h
  Player.cpp/h
```

## Performance
- WDataStore: 1MB chunks
- Character cache: 10 slots
- Item cache: dinâmico

## Operações DB
- Load character list
- Login validation
- Item creation
- Quest cache

---
*Gerenciado pelo sistema de agentes autonomous-ia*