# Análise de Arquivos Críticos para SonarQube

## Conclusão: Todo o código em `client/WoW/Source` é ESSENCIAL

### Por que todo o código está lá?

1. **Decompilação do Wow.exe 3.3.5a** - A maioria dos arquivos contém:
   - `// OFFSET: 0x...` - endereços do binário original
   - `// STATIC: 0x...` - variáveis estáticas
   - `// VERIFY:` - hashes de verificação

2. **Estrutura herdad**a do projeto wowdecomp:
   - O projeto foi decompilado, não reescrito
   - As offsets são necessárias para mapear o código de volta ao binário original
   - Funcionalidade é validada comprovando que o código decompilado reproduz o comportamento do original

### Arquivos que podem ser excluídos do SonarQube (porque NÃO são do projeto)

| Arquivo/Padrão | Motivo |
|----------------|--------|
| `client/ThirdParty/**` | Dependências de terceiros |
| `**/*_Scripts.cpp` | Código decompilado de UI, não gera binário |
| `**/*_CVar.cpp` | Variáveis de console, derivadas de strings |
| `client/bin/**` | Artefatos de build |
| `build/**` | Diretório de build |

### Arquivos CRÍTICOS (não podem ser excluídos)

Todos os arquivos que:

1. **Têm `// OFFSET:` ou `// STATIC:`** - são versão C++ do binário original
2. **Incluem cabeçalhos do projeto** - como `WoW/Source/*.h`
3. **Contêm lógica de jogo** - WorldClient, Game, Glue, etc.

### Por que não substituir por código limpo?

O objetivo não é substituir todo o código legado. Isso seria:
- Uma reescrita completa do cliente WoW
- Impossível sem documentação oficial da Blizzard
- Uma nova aplicação, não uma decompilação

### Estratégia realista

**Manter** todos os arquivos de código jogável, mas:
1. **Corrigir bugs críticos** identificados pelo SonarQube
2. **Ignorar code smells** do código legado (não é prioridade)
3. **Zeroar apenas os verdadeiros problemas de qualidade**

### Métrica esperada após exclusões corretas

| Métrica | Estimado (após limpeza) |
|---------|------------------------|
| Linhas de código | ~15,000 (excluindo ThirdParty e scripts) |
| Bugs críticos | 5-15 (dependendo da qualidade do código) |
| Vulnerabilidades | 0-3 (não é um app web) |
| Code smells | 50-200 (legacy code smells são inevitáveis) |

### Exemplo de classificação

```
ARQUIVO: WorldClient/World.cpp
- Tem OFFSET? Sim (linha 22)
- É essencial? Sim (lógica principal do jogo)
- SonarQube?: Analisar e corrigir bugs críticos

ARQUIVO: Ui/ChatFrame_Scripts.cpp  
- Tem OFFSET? Sim (linha 43)
- É essencial? Não (só UI de chat, decompilado)
- Excluir do SonarQube? Sim
```